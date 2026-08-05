cmake_minimum_required(VERSION 3.16)
project(novengine C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

# Warnings
if(CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
  add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion)
endif()

find_package(SDL2 REQUIRED)

#
# SDL2_ttf is OPTIONAL. The game ships Geneva.ttf and Charcoal.ttf beside
# the executable — they are the faces the original draws with, and the CE
# read-me says so outright ("forced font substitution has been disabled,
# allowing original Mac fonts such as Geneva and Charcoal to work"). When
# SDL2_ttf is present we render with them; when it is not, nov_font falls
# back to its built-in 5x7 glyphs so the build and the tests still run
# without either the library or a local copy of the game.
#
find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
  pkg_check_modules(SDL2_TTF QUIET SDL2_ttf)
  # libmpg123 is OPTIONAL: it decodes the external "Nova Music.mp3" intro
  # track. Without it the game simply has no intro music, as the PE does
  # when the file is absent.
  pkg_check_modules(MPG123 QUIET IMPORTED_TARGET libmpg123)
endif()
if(SDL2_TTF_FOUND)
  message(STATUS "SDL2_ttf found: rendering text with the shipped Mac faces")
else()
  message(STATUS "SDL2_ttf not found: falling back to the built-in 5x7 font")
endif()

set(NOV_CORE_SOURCES
  src/nov_endian.c
  src/nov_rez.c
  src/nov_rmap.c
  src/nov_store.c
  src/nov_path.c
  src/nov_rle.c
  src/nov_shan.c
  src/nov_ship.c
  src/nov_phys.c
  src/nov_syst.c
  src/nov_spob.c
  src/nov_cron.c
  src/nov_junk.c
  src/nov_news.c
  src/nov_oops.c
  src/nov_playerinfo.c
  src/nov_dominate.c
  src/nov_flet.c
  src/nov_ion.c
  src/nov_jam.c
  src/nov_interf.c
  src/nov_keys.c
  src/nov_world.c
  src/nov_pd.c
  src/nov_weap.c
  src/nov_combat.c
  src/nov_traffic.c
  src/nov_traffic_ai.c
  src/nov_traffic_hits.c
  src/nov_pict.c
  src/nov_cicn.c
  src/nov_nebu.c
  src/nov_outf.c
  src/nov_desc.c
  src/nov_port.c
  src/nov_galaxy.c
  src/nov_misn.c
  src/nov_intf.c
  src/nov_ditl.c
  src/nov_strl.c
  src/nov_trade.c
  src/nov_desc_expand.c
  src/nov_escort.c
  src/nov_bits.c
  src/nov_save.c
  src/nov_sound.c
  src/nov_menu.c
  src/nov_dialog.c
  src/nov_prefs.c
  src/nov_govt.c
  src/nov_ai.c
  src/nov_ai_move.c
  src/nov_plt.c
  src/nov_hail.c
  src/nov_char.c
  src/nov_hyper.c
  src/nov_pilotlog.c
  src/nov_validate.c
  src/nov_profile.c
  src/nov_asteroid.c
  src/nov_display.c
  src/nov_map.c
  src/nov_rank.c
  src/nov_log.c
  src/nov_notify.c
  src/nov_mapinfo.c
  src/nov_scriptfx.c
  src/nov_rnd.c
  src/nov_rules.c
  src/nov_starfield.c
  src/nov_pers.c
  src/nov_dude.c
  src/nov_legal.c
  src/nov_board.c
  src/nov_pemath.c
  src/nov_pemap.c
  src/nov_peports.c
  src/nov_shiprt.c
  src/nov_unimplemented.c
)

add_library(novcore STATIC ${NOV_CORE_SOURCES})
target_include_directories(novcore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
if(MPG123_FOUND)
  target_link_libraries(novcore PUBLIC PkgConfig::MPG123)
  target_compile_definitions(novcore PRIVATE NOV_HAVE_MPG123=1)
endif()

# libm for nov_phys (sin/cos/sqrt); needed on Linux, harmless elsewhere.
find_library(NOV_LIBM m)
if(NOV_LIBM)
  target_link_libraries(novcore PUBLIC ${NOV_LIBM})
endif()

add_executable(nov-list tools/nov_list.c)
target_link_libraries(nov-list PRIVATE novcore)

add_executable(nov-export-sprite tools/nov_export_sprite.c)
target_link_libraries(nov-export-sprite PRIVATE novcore)

add_executable(nov-test-ai tools/nov_test_ai.c)
target_link_libraries(nov-test-ai PRIVATE novcore)

add_executable(nov-test-misn tools/nov_test_misn.c)
target_link_libraries(nov-test-misn PRIVATE novcore)

add_executable(nov-test-outf tools/nov_test_outf.c)
target_link_libraries(nov-test-outf PRIVATE novcore)

add_executable(nov-test-escort tools/nov_test_escort.c)
target_link_libraries(nov-test-escort PRIVATE novcore)

add_executable(nov-test-bits tools/nov_test_bits.c)
target_link_libraries(nov-test-bits PRIVATE novcore)

add_executable(nov-test-rle tools/nov_test_rle.c)
target_link_libraries(nov-test-rle PRIVATE novcore)

add_executable(nov-test-rules tools/nov_test_rules.c)
target_link_libraries(nov-test-rules PRIVATE novcore)

add_executable(nov-test-pict tools/nov_test_pict.c)
target_link_libraries(nov-test-pict PRIVATE novcore)

add_executable(nov-test-cicn tools/nov_test_cicn.c)
target_link_libraries(nov-test-cicn PRIVATE novcore)


add_executable(nov-test-goals tools/nov_test_goals.c)
target_link_libraries(nov-test-goals PRIVATE novcore)

add_executable(nov-test-board tools/nov_test_board.c)
target_link_libraries(nov-test-board PRIVATE novcore)

add_executable(nov-test-save tools/nov_test_save.c)
target_link_libraries(nov-test-save PRIVATE novcore)

add_executable(nov-test-sound tools/nov_test_sound.c)
target_link_libraries(nov-test-sound PRIVATE novcore)
if(MPG123_FOUND)
  target_compile_definitions(nov-test-sound PRIVATE NOV_TEST_HAVE_MPG123=1)
endif()

add_executable(nov-test-specials tools/nov_test_specials.c)
target_link_libraries(nov-test-specials PRIVATE novcore)

# PE function census integrity (docs/re/functions-census.tsv).
add_executable(nov-test-census tools/nov_test_census.c)
add_executable(nov-test-pe-map tools/nov_test_pe_map.c)
add_executable(nov-test-phys tools/nov_test_phys.c)
target_link_libraries(nov-test-phys PRIVATE novcore)
add_executable(nov-test-odds tools/nov_test_odds.c)
target_link_libraries(nov-test-odds PRIVATE novcore)
add_executable(nov-test-hits tools/nov_test_hits.c)
target_link_libraries(nov-test-hits PRIVATE novcore)
add_executable(nov-test-playloop tools/nov_test_playloop.c)
target_link_libraries(nov-test-playloop PRIVATE novcore)
add_executable(nov-test-desc tools/nov_test_desc.c)
target_link_libraries(nov-test-desc PRIVATE novcore)
add_executable(nov-test-ships tools/nov_test_ships.c)
target_link_libraries(nov-test-ships PRIVATE novcore)
add_executable(nov-test-traffic tools/nov_test_traffic.c)
target_link_libraries(nov-test-traffic PRIVATE novcore)
add_executable(nov-test-menu tools/nov_test_menu.c)
target_link_libraries(nov-test-menu PRIVATE novcore)

add_executable(nov-test-dialog tools/nov_test_dialog.c)
target_link_libraries(nov-test-dialog PRIVATE novcore)

add_executable(nov-test-pers tools/nov_test_pers.c)
target_link_libraries(nov-test-pers PRIVATE novcore)

add_executable(nov-test-char tools/nov_test_char.c)
target_link_libraries(nov-test-char PRIVATE novcore)

add_executable(nov-test-interf tools/nov_test_interf.c)
target_link_libraries(nov-test-interf PRIVATE novcore)

add_executable(nov-test-jam tools/nov_test_jam.c)
target_link_libraries(nov-test-jam PRIVATE novcore)

add_executable(nov-test-keys tools/nov_test_keys.c)
target_link_libraries(nov-test-keys PRIVATE novcore)

add_executable(nov-test-beam tools/nov_test_beam.c)
target_link_libraries(nov-test-beam PRIVATE novcore)

add_executable(nov-test-ion tools/nov_test_ion.c)
target_link_libraries(nov-test-ion PRIVATE novcore)

add_executable(nov-test-modtype tools/nov_test_modtype.c)
target_link_libraries(nov-test-modtype PRIVATE novcore)

add_executable(nov-test-restypes tools/nov_test_restypes.c)
target_link_libraries(nov-test-restypes PRIVATE novcore)

add_executable(nov-test-flet tools/nov_test_flet.c)
target_link_libraries(nov-test-flet PRIVATE novcore)

add_executable(nov-test-cron tools/nov_test_cron.c)
target_link_libraries(nov-test-cron PRIVATE novcore)

add_executable(nov-test-oops tools/nov_test_oops.c)
target_link_libraries(nov-test-oops PRIVATE novcore)

add_executable(nov-test-junk tools/nov_test_junk.c)
target_link_libraries(nov-test-junk PRIVATE novcore)

add_executable(nov-test-dominate tools/nov_test_dominate.c)
target_link_libraries(nov-test-dominate PRIVATE novcore)

add_executable(nov-test-corpus tools/nov_test_corpus.c)
target_link_libraries(nov-test-corpus PRIVATE novcore)

add_executable(nov-test-display tools/nov_test_display.c)
target_link_libraries(nov-test-display PRIVATE novcore)

add_executable(nov-test-asteroid tools/nov_test_asteroid.c)
target_link_libraries(nov-test-asteroid PRIVATE novcore)

add_executable(nov-test-profile tools/nov_test_profile.c)
target_link_libraries(nov-test-profile PRIVATE novcore)

add_executable(nov-test-validate tools/nov_test_validate.c)
target_link_libraries(nov-test-validate PRIVATE novcore)

add_executable(nov-test-pilotlog tools/nov_test_pilotlog.c)
target_link_libraries(nov-test-pilotlog PRIVATE novcore)

add_executable(nov-test-map tools/nov_test_map.c)
target_link_libraries(nov-test-map PRIVATE novcore)

add_executable(nov-test-gate tools/nov_test_gate.c)
target_link_libraries(nov-test-gate PRIVATE novcore)

add_executable(nov-test-rank tools/nov_test_rank.c)
target_link_libraries(nov-test-rank PRIVATE novcore)

add_executable(nov-test-hyper tools/nov_test_hyper.c)
target_link_libraries(nov-test-hyper PRIVATE novcore)

add_executable(nov-test-pemath tools/nov_test_pemath.c)
target_link_libraries(nov-test-pemath PRIVATE novcore)

add_executable(nov-test-pemap tools/nov_test_pemap.c)
target_link_libraries(nov-test-pemap PRIVATE novcore)

add_executable(nov-test-peports tools/nov_test_peports.c)
target_link_libraries(nov-test-peports PRIVATE novcore)

add_executable(nov-test-shiprt tools/nov_test_shiprt.c)
target_link_libraries(nov-test-shiprt PRIVATE novcore)

add_executable(nov-test-spaceport tools/nov_test_spaceport.c)
target_link_libraries(nov-test-spaceport PRIVATE novcore)

add_executable(nov-test-starfield tools/nov_test_starfield.c)
target_link_libraries(nov-test-starfield PRIVATE novcore)

add_executable(nov-test-hail tools/nov_test_hail.c)
target_link_libraries(nov-test-hail PRIVATE novcore)

add_executable(nov-test-govt tools/nov_test_govt.c)
target_link_libraries(nov-test-govt PRIVATE novcore)

add_executable(nov-test-aitype tools/nov_test_aitype.c)
target_link_libraries(nov-test-aitype PRIVATE novcore)

add_executable(nov-test-dude tools/nov_test_dude.c)
target_link_libraries(nov-test-dude PRIVATE novcore)

add_executable(nov-test-legal tools/nov_test_legal.c)
target_link_libraries(nov-test-legal PRIVATE novcore)

add_executable(nov-test-plunder tools/nov_test_plunder.c)
target_link_libraries(nov-test-plunder PRIVATE novcore)

add_executable(nov-test-trade tools/nov_test_trade.c)
target_link_libraries(nov-test-trade PRIVATE novcore)

add_executable(nov-test-weapons tools/nov_test_weapons.c)
target_link_libraries(nov-test-weapons PRIVATE novcore)

add_executable(nov-test-pd tools/nov_test_pd.c)
target_link_libraries(nov-test-pd PRIVATE novcore)

add_executable(nov-test-walkthrough tools/nov_test_walkthrough.c)
target_link_libraries(nov-test-walkthrough PRIVATE novcore)

add_executable(nov-test-campaign tools/nov_test_campaign.c)
target_link_libraries(nov-test-campaign PRIVATE novcore)
# No novcore link: pure census TSV validation.

# The app layer: everything above novcore that still needs SDL. A library
# rather than a pile of sources in the executable, so a harness can link it
# without linking main() — which is what kept this layer untestable.
# Bitmap font needs SDL headers/link; keep it out of novcore.
add_library(novapp STATIC
  src/nov_audio_sdl.c
  src/nov_app_state.c
  src/nov_draw.c
  src/nov_mapui.c
  src/nov_scriptfx_app.c
  src/nov_dlgui.c
  src/nov_session.c
  src/nov_events.c
  src/nov_player.c
  src/nov_frame_sim.c
  src/nov_frame_draw.c
  src/nov_font.c
  src/nov_status.c
  src/nov_port_ui.c
)
target_link_libraries(novapp PUBLIC novcore SDL2::SDL2)
if(SDL2_TTF_FOUND)
  target_compile_definitions(novapp PUBLIC NOV_HAVE_TTF=1)
  target_include_directories(novapp PUBLIC ${SDL2_TTF_INCLUDE_DIRS})
  target_link_libraries(novapp PUBLIC ${SDL2_TTF_LIBRARIES})
  target_link_directories(novapp PUBLIC ${SDL2_TTF_LIBRARY_DIRS})
endif()
# App headers live beside their sources; novapp consumers need them.
target_include_directories(novapp PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
if(NOT TARGET SDL2::SDL2)
  target_include_directories(novapp PUBLIC ${SDL2_INCLUDE_DIRS})
  target_link_libraries(novapp PUBLIC ${SDL2_LIBRARIES})
endif()

add_executable(novengine
  src/main.c
)
target_link_libraries(novengine PRIVATE novapp novcore SDL2::SDL2)

# App-layer harness: links novapp, so it reaches the state and helpers that
# used to live in the same translation unit as main().
add_executable(nov-test-app tools/nov_test_app.c)
target_link_libraries(nov-test-app PRIVATE novapp)

# Audio device adapter: exercises init/pump/shutdown against SDL's dummy
# audio driver, so the mixer-to-device path cannot silently vanish again.
add_executable(nov-test-audio-sdl tools/nov_test_audio_sdl.c)
target_link_libraries(nov-test-audio-sdl PRIVATE novapp)

# Presentation regression: draws into an offscreen software renderer and
# compares a coarse ink signature, so a surface that stops drawing fails.
add_executable(nov-test-render tools/nov_test_render.c)
target_link_libraries(nov-test-render PRIVATE novapp)

# Mission-offer dialog layout and hit-testing (PE FUN_00442510/FUN_004a1670).
add_executable(nov-test-portoffer tools/nov_test_portoffer.c)
target_link_libraries(nov-test-portoffer PRIVATE novapp)

# On some Homebrew installs the imported target is SDL2::SDL2, on others
# only the legacy SDL2_LIBRARIES variables exist.
if(NOT TARGET SDL2::SDL2)
  target_include_directories(novengine PRIVATE ${SDL2_INCLUDE_DIRS})
  target_link_libraries(novengine PRIVATE ${SDL2_LIBRARIES})
endif()

# `make game` builds just the engine; `make world` builds everything,
# debug/test binaries included. The property read must precede the two
# custom targets so they don't depend on themselves.
get_property(NOV_ALL_TARGETS DIRECTORY PROPERTY BUILDSYSTEM_TARGETS)
add_custom_target(game DEPENDS novengine)
add_custom_target(world DEPENDS ${NOV_ALL_TARGETS})

install(TARGETS novengine nov-list nov-export-sprite RUNTIME DESTINATION bin)
