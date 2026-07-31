#!/usr/bin/env python3
"""Parse mirrored EVN walkthrough HTML into a linked-list RE corpus.

Reads walkthrough/html/*.html (Slagblah / escape-velocity.games mirror),
writes:
  data/walkthrough.json
  data/bit_index.json
  md/INDEX.md + per-story + resid/bit/cross indexes
  README.md
"""
from __future__ import annotations

import html
import json
import re
import sys
from collections import OrderedDict, defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
BASE = ROOT / "html"
OUT_DATA = ROOT / "data"
OUT_MD = ROOT / "md"

FILES = {
    "vellos": "vellos.html",
    "polaris": "polaris.html",
    "auroran": "auroran.html",
    "rebellion": "rebellion.html",
    "federation": "federation.html",
    "pirate": "pirate.html",
    "wildgeese": "wildgeese.html",
    "bountyhunter": "bountyhunter.html",
    "sidemissions": "sidemissions.html",
}

STORY_META = {
    "vellos": {"title": "Vell-os", "kind": "major"},
    "polaris": {"title": "Polaris", "kind": "major"},
    "auroran": {"title": "Auroran", "kind": "major"},
    "rebellion": {"title": "Rebellion", "kind": "major"},
    "federation": {"title": "Federation", "kind": "major"},
    "pirate": {"title": "Pirate", "kind": "major"},
    "wildgeese": {"title": "Wild Geese", "kind": "minor"},
    "bountyhunter": {"title": "Bounty Hunter", "kind": "minor"},
    "sidemissions": {"title": "Side Missions", "kind": "side"},
}

SOURCE_URL = "https://escape-velocity.games/EVN_Walkthroughs/html/index.html"
BASED_ON = "EV Nova 1.0.3 (Slagblah walkthroughs, last update 2004-03-03)"

FIELD_KEYS = [
    "Available from",
    "Travel to",
    "Return to",
    "Ship Location",
    "Ship Goal",
    "Location",
    "Random",
    "Legal Record",
    "Combat Rating",
    "Ship Type",
    "Cargo",
    "Time Limit",
    "Pay Type",
    "Pay Value",
    "Comp Govt.",
    "Comp Legal Reward",
    "Notes",
    "AvailBits",
    "OnAccept",
    "OnRefuse",
    "OnSuccess",
    "OnFailure",
    "OnAbort",
    "OnShipDone",
    "Pre-Holdoff",
    "OnEnd",
    "First Day",
    "Last Day",
    "Random (days)",
    "Duration",
]

ON_LINK_RE = re.compile(
    r'<A\s+HREF="([^"#]+)(?:#([^"]*))?"[^>]*>\s*(On\w+|AvailBits)\s*:</A>\s*([^<\n]*)',
    re.I,
)
PLAIN_ON_RE = re.compile(
    r"(AvailBits|OnAccept|OnRefuse|OnSuccess|OnFailure|OnAbort|OnShipDone|OnEnd|Pre-Holdoff)\s*:\s*([^<\n]*)",
    re.I,
)
HREF_RE = re.compile(r'<A\s+HREF="([^"#]+)(?:#([^"]*))?"[^>]*>([^<]*)</A>', re.I)
NAME_RE = re.compile(r'<A\s+NAME="([^"]+)"\s*></A>', re.I)
ARROW_SPLIT_RE = re.compile(r'<IMG\s+[^>]*SRC="images/[^"]*(?:arrow|harrow|leftarrow|rightarrow)[^"]*"', re.I)
GLOSSARY_ANCHORS = {
    "MissionNum",
    "ResID",
    "MissionName",
    "AvailFrom",
    "TravTo",
    "RetTo",
    "ShipLoc",
    "ShipGoal",
    "Loc",
    "Rand",
    "LegalRec",
    "CombatRating",
    "ShipType",
    "Cargo",
    "TimeLim",
    "PayType",
    "PayVal",
    "CompGovt",
    "CompLegal",
    "AvailBits",
    "OnAccept",
    "OnRefuse",
    "OnSuccess",
    "OnFailure",
    "OnAbort",
    "OnShipDone",
}


def decode(s: str | None) -> str:
    if s is None:
        return ""
    s = html.unescape(s)
    s = s.replace("\xa0", " ")
    return re.sub(r"\s+", " ", s).strip()


def strip_tags(s: str) -> str:
    s = re.sub(r"<br\s*/?>", "\n", s, flags=re.I)
    s = re.sub(r"<p\s*/?>", "\n", s, flags=re.I)
    s = re.sub(r"<[^>]+>", "", s)
    return html.unescape(s)


def parse_header_text(text: str) -> dict:
    text = decode(text)
    m = re.match(r"^(.+?)\s+(\d+[a-zA-Z]?)\s*\((\d+)\)\s*:\s*(.+)$", text)
    if m:
        return {
            "kind": "mission",
            "label": m.group(1).strip(),
            "seq": m.group(2).strip(),
            "resid": int(m.group(3)),
            "name": m.group(4).strip(),
            "title_raw": text,
        }
    m = re.match(r"^(.+?)\s*\((\d+)\)\s*:?\s*(.*)$", text)
    if m:
        label = m.group(1).strip()
        rest = m.group(3).strip()
        low = label.lower()
        if "cron" in low or "holdoff" in low or "delay" in low:
            kind = "cron"
        elif "link" in low:
            kind = "link_mission"
        else:
            kind = "node"
        return {
            "kind": kind,
            "label": label,
            "seq": None,
            "resid": int(m.group(2)),
            "name": rest or label,
            "title_raw": text,
        }
    return {
        "kind": "other",
        "label": text,
        "seq": None,
        "resid": None,
        "name": text,
        "title_raw": text,
    }


def parse_fields(body: str) -> tuple[dict, list]:
    fields: dict = {}
    links: list = []
    for m in ON_LINK_RE.finditer(body):
        href_file, href_anchor, key, val = m.group(1), m.group(2), m.group(3), m.group(4)
        key = key.strip()
        fields[key] = decode(val)
        links.append(
            {
                "via": key,
                "file": href_file.split("/")[-1],
                "anchor": href_anchor or "",
            }
        )
    for m in PLAIN_ON_RE.finditer(body):
        key, val = m.group(1), decode(m.group(2))
        if key not in fields:
            fields[key] = val

    plain = strip_tags(body)
    plain = re.sub(r"[ \t]+", " ", plain)
    plain = re.sub(r"\n+", "\n", plain)

    for key in FIELD_KEYS:
        if key in (
            "AvailBits",
            "OnAccept",
            "OnRefuse",
            "OnSuccess",
            "OnFailure",
            "OnAbort",
            "OnShipDone",
            "OnEnd",
            "Pre-Holdoff",
        ):
            continue
        next_keys = [k for k in FIELD_KEYS if k != key]
        pat = re.compile(
            r"(?:^|\n)\s*"
            + re.escape(key)
            + r"\s*:\s*(.*?)(?=(?:^|\n)\s*(?:"
            + "|".join(re.escape(k) for k in next_keys)
            + r")\s*:|\Z)",
            re.S | re.I,
        )
        m = pat.search(plain)
        if m:
            fields[key] = re.sub(r"\s+", " ", m.group(1)).strip()

    for key in (
        "Available from",
        "Travel to",
        "Return to",
        "Ship Location",
        "Ship Goal",
        "Location",
        "Random",
        "Legal Record",
        "Combat Rating",
        "Ship Type",
        "Cargo",
        "Time Limit",
        "Pay Type",
        "Pay Value",
        "Comp Govt.",
        "Comp Legal Reward",
        "Notes",
        "Pre-Holdoff",
        "OnEnd",
    ):
        if key in fields:
            continue
        m = re.search(re.escape(key) + r"\s*:\s*([^\n]+)", plain, re.I)
        if m:
            fields[key] = re.sub(r"\s+", " ", m.group(1)).strip()

    # Offer text is not Notes; drop bleed of "Offer Text ..."
    if "Notes" in fields:
        notes = fields["Notes"]
        notes = re.split(r"\bOffer Text\b", notes, maxsplit=1)[0].strip()
        notes = re.split(r"\bAvailBits\b", notes, maxsplit=1)[0].strip()
        if notes in ("", "—", "-"):
            fields.pop("Notes", None)
        else:
            fields["Notes"] = notes

    notes_section = re.search(
        r"Notes:\s*(.*?)(?:AvailBits:|Offer Text|OnAccept:|$)", body, re.S | re.I
    )
    if notes_section:
        for hm in HREF_RE.finditer(notes_section.group(1)):
            links.append(
                {
                    "via": "Notes",
                    "file": hm.group(1).split("/")[-1],
                    "anchor": hm.group(2) or "",
                    "text": decode(hm.group(3)),
                }
            )
    return fields, links


def clean_header(s: str) -> str:
    """Strip tags (including unclosed) and collapse whitespace for titles."""
    s = re.sub(r"<[^>]*>", " ", s)  # complete tags
    s = re.sub(r"<[^>]*$", " ", s)  # unclosed trailing tag
    s = re.sub(r"<.*", " ", s)  # any remaining < junk
    return decode(s)


def header_after_anchor(text: str, pos: int) -> str:
    chunk = text[pos : pos + 400]
    # Prefer text up to the end of the header cell/font, not past a new tag open
    m = re.match(
        r"\s*(?:</?FONT[^>]*>\s*)*([^<]*?)\s*(?:</FONT>|</TH>|</TD>|<BR|<P|<TR|</TR|<TABLE|<IMG|<)",
        chunk,
        re.I | re.S,
    )
    if m and clean_header(m.group(1)):
        return clean_header(m.group(1))
    # Fallback: first line-ish of plain text only
    plain = re.split(r"<", chunk, maxsplit=1)[0]
    return clean_header(plain)


def body_after_header(text: str, pos: int) -> str:
    """Content for this node only: until next NAME, flow arrow, or next card-ish TH."""
    nxt = NAME_RE.search(text, pos)
    end = nxt.start() if nxt else len(text)
    foot = re.search(
        r"Last Update:|Direct questions|Created and maintained", text[pos:end], re.I
    )
    if foot:
        end = pos + foot.start()
    body = text[pos:end]
    # Flow arrows separate sibling cards in document order
    parts = ARROW_SPLIT_RE.split(body, maxsplit=1)
    body = parts[0]
    # Also stop at a new outer linkline table that starts another card
    # (side-by-side branches without an arrow between named nodes are cut by NAME).
    # Truncate trailing Pre-Holdoff/OnEnd that belong to unanchored crons only if
    # this body already has AvailBits (i.e. is a mission card).
    if re.search(r"AvailBits\s*:", body, re.I):
        # Keep On* block; drop a following mini-card that only has Pre-Holdoff
        body = re.split(
            r"(?=<TABLE[^>]*class=[\"']?linkline)", body, maxsplit=1, flags=re.I
        )[0]
        # If Pre-Holdoff appears AFTER OnShipDone, it's the next cron card
        m_onship = re.search(r"OnShipDone\s*:", body, re.I)
        if m_onship:
            after = body[m_onship.end() :]
            # keep rest of OnShipDone line only
            line_end = re.search(r"[\n<]", after)
            keep = after[: line_end.start()] if line_end else after
            head = body[: m_onship.end()] + keep
            # if Pre-Holdoff appears later, drop it
            if re.search(r"Pre-Holdoff\s*:", after, re.I):
                body = head
    return body


def parse_file(story_key: str, filename: str) -> list[dict]:
    text = (BASE / filename).read_text(encoding="latin-1", errors="replace")
    nodes: list[dict] = []

    for m in NAME_RE.finditer(text):
        anchor = m.group(1)
        if anchor in GLOSSARY_ANCHORS:
            continue
        htext = header_after_anchor(text, m.end())
        header = parse_header_text(htext)
        body = body_after_header(text, m.end())
        fields, links = parse_fields(body)
        # Only broaden the header when we got nothing usable (not for bare
        # link/track labels with empty fields — those are valid "other" nodes).
        if not header["title_raw"].strip():
            h2 = clean_header(text[m.end() : m.end() + 200])
            header = parse_header_text(h2)
        # Always scrub residual markup from titles
        header["title_raw"] = clean_header(header["title_raw"])
        header["name"] = clean_header(header.get("name") or "")
        header["label"] = clean_header(header.get("label") or "")
        nodes.append(
            {
                "story": story_key,
                "anchor": anchor,
                **header,
                "fields": fields,
                "links": links,
                "source_file": filename,
                "pos": m.start(),
            }
        )

    # Unanchored cron / holdoff cards
    for m in re.finditer(
        r"<(?:TH|FONT)[^>]*>\s*(?:<FONT[^>]*>)?\s*"
        r"([^<]*?(?:[Cc]ron|[Hh]oldoff)[^<]*\(\d+\)[^<]*)",
        text,
    ):
        if NAME_RE.search(text[max(0, m.start() - 80) : m.start() + 80]):
            continue
        htext = decode(m.group(1))
        header = parse_header_text(htext)
        body = text[m.end() : m.end() + 800]
        body = re.split(r"</TABLE>", body, maxsplit=1, flags=re.I)[0]
        body = ARROW_SPLIT_RE.split(body, maxsplit=1)[0]
        fields, links = parse_fields(body)
        nodes.append(
            {
                "story": story_key,
                "anchor": None,
                **header,
                "fields": fields,
                "links": links,
                "source_file": filename,
                "pos": m.start(),
            }
        )

    nodes.sort(key=lambda n: n["pos"])
    return nodes


def node_id(n: dict) -> str:
    if n.get("anchor"):
        return f"{n['story']}#{n['anchor']}"
    if n.get("resid") is not None:
        safe = re.sub(
            r"[^A-Za-z0-9_-]+", "_", str(n.get("seq") or n.get("name", ""))[:30]
        )
        return f"{n['story']}#resid-{n['resid']}-{safe}"
    return f"{n['story']}#pos-{n['pos']}"


def build_graph() -> tuple[dict, dict, list, list, dict]:
    all_nodes: list[dict] = []
    by_story: OrderedDict = OrderedDict()
    for key, fn in FILES.items():
        nodes = parse_file(key, fn)
        by_story[key] = nodes
        all_nodes.extend(nodes)

    for n in all_nodes:
        n["id"] = node_id(n)

    id_counts: dict[str, int] = defaultdict(int)
    for n in all_nodes:
        id_counts[n["id"]] += 1
    for n in all_nodes:
        if id_counts[n["id"]] > 1:
            n["id"] = f"{n['id']}@pos{n['pos']}"

    anchor_map: dict = {}
    for n in all_nodes:
        if n.get("anchor"):
            anchor_map[(n["source_file"], n["anchor"])] = n["id"]
            anchor_map[n["anchor"]] = n["id"]

    resid_map: dict[int, list] = defaultdict(list)
    for n in all_nodes:
        if n.get("resid") is not None:
            resid_map[n["resid"]].append(n["id"])

    edges = []
    for n in all_nodes:
        for L in n.get("links", []):
            target_file = L["file"]
            anchor = L.get("anchor") or ""
            tid = None
            if anchor:
                tid = anchor_map.get((target_file, anchor)) or anchor_map.get(anchor)
            elif target_file.endswith(".html"):
                tid = f"story:{target_file.replace('.html', '')}"
            edges.append(
                {
                    "from": n["id"],
                    "to": tid,
                    "to_ref": f"{target_file}#{anchor}" if anchor else target_file,
                    "via": L["via"],
                    "text": L.get("text"),
                }
            )

    doc_order_edges = []
    for story, nodes in by_story.items():
        for i in range(len(nodes) - 1):
            doc_order_edges.append(
                {
                    "from": nodes[i]["id"],
                    "to": nodes[i + 1]["id"],
                    "via": "doc_order",
                }
            )

    bit_index: dict[str, list] = defaultdict(list)
    token_re = re.compile(r"[!]?[A-Za-z]\d+")
    for n in all_nodes:
        for key in (
            "AvailBits",
            "OnAccept",
            "OnRefuse",
            "OnSuccess",
            "OnFailure",
            "OnAbort",
            "OnShipDone",
            "OnEnd",
        ):
            val = n["fields"].get(key, "") or ""
            for tok in token_re.findall(val):
                bare = tok.lstrip("!")
                bit_index[bare].append(
                    {"node": n["id"], "field": key, "expr_token": tok}
                )

    out = {
        "source": SOURCE_URL,
        "mirror": "walkthrough/html/",
        "based_on": BASED_ON,
        "stories": {
            k: {
                **STORY_META[k],
                "file": FILES[k],
                "node_count": len(by_story[k]),
                "nodes": [
                    {
                        "id": n["id"],
                        "anchor": n["anchor"],
                        "kind": n["kind"],
                        "label": n["label"],
                        "seq": n["seq"],
                        "resid": n["resid"],
                        "name": n["name"],
                        "title": n["title_raw"],
                        "fields": n["fields"],
                        "explicit_links": n["links"],
                    }
                    for n in by_story[k]
                ],
            }
            for k in by_story
        },
        "edges": edges,
        "doc_order_edges": doc_order_edges,
        "resid_index": {str(k): v for k, v in sorted(resid_map.items())},
        "stats": {
            "nodes": len(all_nodes),
            "missions": sum(1 for n in all_nodes if n["kind"] == "mission"),
            "crons": sum(1 for n in all_nodes if n["kind"] == "cron"),
            "link_missions": sum(1 for n in all_nodes if n["kind"] == "link_mission"),
            "semantic_edges": len(edges),
            "bit_tokens": len(bit_index),
            "unique_resids": len(resid_map),
        },
    }
    return out, bit_index, all_nodes, edges, by_story


def esc(s) -> str:
    if not s:
        return ""
    return str(s).replace("|", "\\|")


def write_markdown(data: dict, bit_index: dict) -> None:
    OUT_MD.mkdir(parents=True, exist_ok=True)

    nodes_by_id = {}
    for sk, story in data["stories"].items():
        for n in story["nodes"]:
            nodes_by_id[n["id"]] = n

    incoming: dict[str, list] = defaultdict(list)
    outgoing: dict[str, list] = defaultdict(list)
    for e in data["edges"]:
        if e.get("to"):
            outgoing[e["from"]].append(e)
            incoming[e["to"]].append(e)

    def link_node(nid, label=None):
        n = nodes_by_id.get(nid)
        if not n:
            if nid and str(nid).startswith("story:"):
                sk = str(nid).split(":", 1)[1]
                return f"[{sk}]({sk}.md)"
            return f"`{nid}`"
        story = n["id"].split("#")[0]
        anchor = n.get("anchor") or re.sub(
            r"[^A-Za-z0-9_-]+", "-", n["id"].split("#", 1)[1]
        )
        if n.get("resid") is not None:
            text = label or (
                f"{n.get('label', '')} {n['seq']} ({n['resid']})".strip()
                if n.get("seq")
                else f"mïsn {n['resid']}"
            )
        else:
            text = label or (n.get("title") or n.get("name") or n["id"])
        return f"[{esc(text)}]({story}.md#{anchor.lower()})"

    def md_anchor(n):
        if n.get("anchor"):
            return n["anchor"]
        return re.sub(r"[^A-Za-z0-9_-]+", "-", n["id"].split("#", 1)[1])

    bit_keys = [
        "AvailBits",
        "OnAccept",
        "OnRefuse",
        "OnSuccess",
        "OnFailure",
        "OnAbort",
        "OnShipDone",
        "OnEnd",
    ]

    def format_node(n, prev_id=None, next_id=None):
        lines = []
        a = md_anchor(n)
        title = n.get("title") or n.get("name") or n["id"]
        lines.append(f'<a id="{a}"></a>')
        lines.append(f'<a id="{a.lower()}"></a>')
        kind = n.get("kind", "node")
        resid = n.get("resid")
        if resid is not None:
            lines.append(f"### [{kind}] mïsn/crön **{resid}** — {title}")
        else:
            lines.append(f"### [{kind}] {title}")
        lines.append("")
        nav = []
        if prev_id:
            nav.append(f"← prev (doc): {link_node(prev_id)}")
        if next_id:
            nav.append(f"next (doc): {link_node(next_id)} →")
        if nav:
            lines.append(" | ".join(nav))
            lines.append("")

        f = n.get("fields") or {}
        meta_rows = []
        for key in [
            "Available from",
            "Travel to",
            "Return to",
            "Ship Location",
            "Ship Goal",
            "Location",
            "Random",
            "Legal Record",
            "Combat Rating",
            "Ship Type",
            "Cargo",
            "Time Limit",
            "Pay Type",
            "Pay Value",
            "Comp Govt.",
            "Comp Legal Reward",
            "Pre-Holdoff",
            "OnEnd",
            "Notes",
        ]:
            if f.get(key):
                meta_rows.append((key, f[key]))
        if meta_rows:
            lines.append("| Field | Value |")
            lines.append("|---|---|")
            for k, v in meta_rows:
                lines.append(f"| {k} | {esc(v)} |")
            lines.append("")

        if any(f.get(k) for k in bit_keys) or any(
            e["via"] in bit_keys for e in outgoing.get(n["id"], [])
        ):
            lines.append("**Control bits / lifecycle**")
            lines.append("")
            lines.append("| Hook | Expression | Flow |")
            lines.append("|---|---|---|")
            for k in bit_keys:
                has_link = any(e["via"] == k for e in outgoing.get(n["id"], []))
                if not f.get(k) and not has_link:
                    continue
                expr = f.get(k) or "*(empty)*"
                flows = [e for e in outgoing.get(n["id"], []) if e["via"] == k]
                flow_s = (
                    ", ".join(link_node(e["to"]) for e in flows) if flows else "—"
                )
                lines.append(f"| `{k}` | `{esc(expr)}` | {flow_s} |")
            lines.append("")

        other_links = [
            e for e in outgoing.get(n["id"], []) if e["via"] not in bit_keys
        ]
        if other_links:
            lines.append("**References**")
            for e in other_links:
                t = e.get("text") or e.get("to_ref") or ""
                target = (
                    link_node(e["to"], t) if e.get("to") else e.get("to_ref")
                )
                lines.append(f"- via {e['via']}: {target}")
            lines.append("")

        ins = incoming.get(n["id"], [])
        if ins:
            lines.append("**Inbound from**")
            for e in ins:
                lines.append(f"- {link_node(e['from'])} — `{e['via']}`")
            lines.append("")

        lines.append(f"- **id**: `{n['id']}`")
        if n.get("anchor"):
            story = n["id"].split("#")[0]
            lines.append(
                f"- **html**: [`{story}.html#{n['anchor']}`](../html/{story}.html#{n['anchor']})"
            )
        lines.append("")
        lines.append("---")
        lines.append("")
        return "\n".join(lines)

    for sk, story in data["stories"].items():
        nodes = story["nodes"]
        lines = [
            f"# {story['title']} Walkthrough",
            "",
            f"**Kind**: {story['kind']}  ",
            f"**Source HTML**: [`html/{story['file']}`](../html/{story['file']})  ",
            f"**Nodes**: {story['node_count']}  ",
            f"**Upstream**: [escape-velocity.games]({data['source']})",
            "",
            "[← Index](INDEX.md) · [ResID index](resid-index.md) · [Bit index](bit-index.md)",
            "",
            "## Linked list (document order)",
            "",
        ]
        for i, n in enumerate(nodes):
            resid = f"`{n['resid']}`" if n.get("resid") is not None else "—"
            kind = n.get("kind", "?")
            title = n.get("title") or n.get("name") or n["id"]
            a = md_anchor(n)
            succ = [
                e for e in outgoing.get(n["id"], []) if e["via"] == "OnSuccess"
            ]
            succ_s = ""
            if succ:
                succ_s = " → " + ", ".join(
                    link_node(e["to"]) for e in succ if e.get("to")
                )
            lines.append(
                f"{i+1}. [{kind}] {resid} [{esc(title)}](#{a.lower()}){succ_s}"
            )
        lines.append("")
        lines.append("## Nodes")
        lines.append("")
        for i, n in enumerate(nodes):
            prev_id = nodes[i - 1]["id"] if i > 0 else None
            next_id = nodes[i + 1]["id"] if i + 1 < len(nodes) else None
            lines.append(format_node(n, prev_id, next_id))
        (OUT_MD / f"{sk}.md").write_text("\n".join(lines))

    # ResID index
    lines = [
        "# mïsn / crön ResID index",
        "",
        "All resource IDs referenced by the walkthrough, with back-links.",
        "",
        "[← Index](INDEX.md)",
        "",
        "| ResID | Kind | Title | Story node |",
        "|---:|---|---|---|",
    ]
    for resid, nids in sorted(
        ((int(k), v) for k, v in data["resid_index"].items()), key=lambda x: x[0]
    ):
        for nid in nids:
            n = nodes_by_id.get(nid, {})
            lines.append(
                f"| {resid} | {n.get('kind', '?')} | {esc(n.get('title') or n.get('name') or '')} | {link_node(nid)} |"
            )
    (OUT_MD / "resid-index.md").write_text("\n".join(lines))

    # Bit index
    lines = [
        "# Control-bit / token index",
        "",
        "Tokens from AvailBits / OnAccept / OnRefuse / OnSuccess / OnFailure / OnAbort / OnShipDone / OnEnd.",
        "",
        "Common prefixes (Nova / CE): `b`/`!b` control bits, `S` start mïsn, `A` abort mïsn, "
        "`G`/`g` legal, `K`/`k` kill përs, `D` dominate, plus rarer `L`/`H`/`T`/`F`/`X` ops.",
        "",
        "[← Index](INDEX.md)",
        "",
        f"**Unique tokens**: {len(bit_index)}",
        "",
        "| Token | Refs | Sample nodes |",
        "|---|---:|---|",
    ]

    def bit_sort_key(k):
        m = re.match(r"([A-Za-z]+)(\d+)", k)
        if m:
            return (m.group(1).lower(), int(m.group(2)))
        return (k, 0)

    for tok in sorted(bit_index.keys(), key=bit_sort_key):
        refs = bit_index[tok]
        samples = []
        seen = set()
        for r in refs:
            if r["node"] in seen:
                continue
            seen.add(r["node"])
            samples.append(f"{link_node(r['node'])} `{r['field']}`")
            if len(samples) >= 4:
                break
        lines.append(f"| `{tok}` | {len(refs)} | {'; '.join(samples)} |")
    (OUT_MD / "bit-index.md").write_text("\n".join(lines))

    # Cross-story links
    cross = []
    for e in data["edges"]:
        if not e.get("to"):
            continue
        src = e["from"].split("#")[0]
        dst = (
            e["to"].split("#")[0]
            if "#" in str(e["to"])
            else str(e["to"]).replace("story:", "")
        )
        if src != dst:
            cross.append(e)
    lines = [
        "# Cross-storyline links",
        "",
        "Semantic edges that leave one storyline for another (crossovers, refuse→other, etc.).",
        "",
        "[← Index](INDEX.md)",
        "",
        "| From | Via | To |",
        "|---|---|---|",
    ]
    for e in cross:
        lines.append(
            f"| {link_node(e['from'])} | `{e['via']}` | {link_node(e['to'])} |"
        )
    (OUT_MD / "cross-links.md").write_text("\n".join(lines))

    stats = data["stats"]
    lines = [
        "# EV Nova Walkthrough — RE corpus",
        "",
        "Local mirror + linked-list graph of Slagblah’s EVN walkthroughs, structured for "
        "reverse-engineering mïsn flow, control bits, and ResIDs against CE data / Ghidra.",
        "",
        "## Source",
        "",
        f"- **Upstream**: [{data['source']}]({data['source']})",
        f"- **Based on**: {data['based_on']}",
        f"- **Local HTML mirror**: [`html/`](../html/) (offline copy of pages + images + CSS)",
        f"- **Machine-readable**: [`data/walkthrough.json`](../data/walkthrough.json), [`data/bit_index.json`](../data/bit_index.json)",
        f"- **Parser**: [`tools/parse_walkthrough.py`](../tools/parse_walkthrough.py)",
        "",
        "## Stats",
        "",
        "| Metric | Count |",
        "|---|---:|",
    ]
    for k, v in stats.items():
        lines.append(f"| {k} | {v} |")
    lines += [
        "",
        "## Storylines (linked lists)",
        "",
        "### Major",
        "",
    ]
    for sk in [
        "vellos",
        "polaris",
        "auroran",
        "rebellion",
        "federation",
        "pirate",
    ]:
        s = data["stories"][sk]
        lines.append(
            f"- **[{s['title']}]({sk}.md)** — {s['node_count']} nodes · [`html/{s['file']}`](../html/{s['file']})"
        )
    lines += ["", "### Minor", ""]
    for sk in ["wildgeese", "bountyhunter"]:
        s = data["stories"][sk]
        lines.append(
            f"- **[{s['title']}]({sk}.md)** — {s['node_count']} nodes · [`html/{s['file']}`](../html/{s['file']})"
        )
    s = data["stories"]["sidemissions"]
    lines += [
        "",
        "### Side",
        "",
        f"- **[{s['title']}](sidemissions.md)** — {s['node_count']} nodes · [`html/{s['file']}`](../html/{s['file']})",
        "",
        "## Reference indexes",
        "",
        "- [ResID index](resid-index.md) — every mïsn/crön ID → node",
        "- [Bit / token index](bit-index.md) — every `b`/`S`/`G`/`K`/… token → missions",
        "- [Cross-storyline links](cross-links.md) — refuse/crossover edges",
        "",
        "## Walkthrough field key (from original glossary)",
        "",
        "Each mission node carries the PE-facing fields useful for RE:",
        "",
        "| Field | RE use |",
        "|---|---|",
        "| ResID | mïsn resource id (CE blob / Nova Bible) |",
        "| Available from / Travel to / Return to | spöb + sÿst ids |",
        "| Ship Location / Ship Goal | special-ship spawn + goal enum |",
        "| Location | bar / mission computer / spaceport / … |",
        "| Random / Legal Record / Combat Rating | AvailRandom / AvailRecord / AvailRating |",
        "| Cargo / Time Limit / Pay* | cargo, fail timer, reward |",
        "| AvailBits | control-bit predicate |",
        "| OnAccept / OnRefuse / OnSuccess / OnFailure / OnAbort / OnShipDone | lifecycle set-expressions |",
        "| crön Pre-Holdoff / OnEnd | timed bit clear/set between missions |",
        "",
        "## How to use for RE",
        "",
        "1. Pick a campaign path (e.g. Vell-os) and walk the linked list.",
        "2. For a failing gate, look up the `AvailBits` expression in [bit-index](bit-index.md) and see who sets those bits.",
        "3. Cross-check ResID against CE `mïsn` via `nov-list` / Ghidra resource.map.",
        "4. Crossovers (Vell-os refuse → Polaris, Wild Geese → Auroran, etc.) are in [cross-links](cross-links.md).",
        "5. Original HTML remains authoritative for offer text and arrow diagrams under [`html/`](../html/).",
        "",
        "## Original site map",
        "",
        "- [html/index.html](../html/index.html) — glossary, combat ratings, legal scale, walkthrough key",
    ]
    for sk, s in data["stories"].items():
        lines.append(f"- [html/{s['file']}](../html/{s['file']}) — {s['title']}")
    lines.append("")
    (OUT_MD / "INDEX.md").write_text("\n".join(lines))

    readme = f"""# EV Nova Walkthrough (local RE corpus)

Mirror of [Slagblah’s EVN Walkthroughs]({data['source']}) plus a **linked-list graph** of every mission/cron node with ResIDs, AvailBits, On* lifecycle hooks, and cross-story edges — for reverse-engineering against CE data and Ghidra.

## Layout

| Path | What |
|---|---|
| [`html/`](html/) | Offline HTML mirror (pages, CSS, flow arrows) |
| [`md/INDEX.md`](md/INDEX.md) | Linked-list entry point |
| [`md/<story>.md`](md/) | Per-storyline linked lists |
| [`md/resid-index.md`](md/resid-index.md) | mïsn/crön ResID → node |
| [`md/bit-index.md`](md/bit-index.md) | control-bit token → missions |
| [`md/cross-links.md`](md/cross-links.md) | inter-storyline edges |
| [`data/walkthrough.json`](data/walkthrough.json) | Full graph (machine-readable) |
| [`data/bit_index.json`](data/bit_index.json) | Token → ref list |
| [`tools/parse_walkthrough.py`](tools/parse_walkthrough.py) | Regenerator |

## Stats

- **{stats['nodes']}** nodes ({stats['missions']} missions, {stats['crons']} crons, {stats['link_missions']} link missions)
- **{stats['unique_resids']}** unique ResIDs
- **{stats['semantic_edges']}** semantic edges
- **{stats['bit_tokens']}** unique bit/tokens

## Quick start

Open [`md/INDEX.md`](md/INDEX.md). For PE mïsn work, prefer ResID + AvailBits/On* over narrative text.

Regenerate after editing HTML:

```bash
python3 walkthrough/tools/parse_walkthrough.py
```
"""
    (ROOT / "README.md").write_text(readme)


def main() -> int:
    if not BASE.exists():
        print(f"Missing HTML mirror at {BASE}", file=sys.stderr)
        return 1
    data, bit_index, all_nodes, edges, by_story = build_graph()
    OUT_DATA.mkdir(parents=True, exist_ok=True)
    (OUT_DATA / "walkthrough.json").write_text(json.dumps(data, indent=2))

    def bit_sort_key(k):
        m = re.match(r"([A-Za-z]+)(\d+)", k)
        if m:
            return (m.group(1).lower(), int(m.group(2)))
        return (k, 0)

    (OUT_DATA / "bit_index.json").write_text(
        json.dumps(
            {k: bit_index[k] for k in sorted(bit_index.keys(), key=bit_sort_key)},
            indent=2,
        )
    )
    write_markdown(data, bit_index)

    print("stats:", data["stats"])
    for key, nodes in by_story.items():
        print(
            f"  {key}: {len(nodes)} nodes "
            f"(m={sum(1 for n in nodes if n['kind']=='mission')} "
            f"c={sum(1 for n in nodes if n['kind']=='cron')} "
            f"l={sum(1 for n in nodes if n['kind']=='link_mission')})"
        )
    # sanity: Vellos1 should not own Pre-Holdoff
    v1 = next(n for n in all_nodes if n.get("anchor") == "Vellos1")
    assert "Pre-Holdoff" not in v1["fields"], v1["fields"]
    print("OK: Vellos1 fields clean")
    unres = [e for e in edges if not e["to"]]
    print(f"unresolved edges: {len(unres)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
