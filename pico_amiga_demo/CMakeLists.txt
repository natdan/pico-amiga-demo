
add_executable(pico_amiga_demo
	main.c
	amiga.h
	amiga.c
	audio.h
	screen_one.h
	screen_one.c
	screen_boing.h
	screen_boing.c
	screen_two.h
	screen_two.c
	font_arial_128.c
	footsteps_mod.h
	one_more_amiga_fnt.h
	ang-font.h
	sprites_with_ketchup.h
	sprites_with_ketchup.c
	boing_ball.h
	# pparanoy_mod.h
)

target_compile_options(pico_amiga_demo PRIVATE -Wall)

target_include_directories(pico_amiga_demo PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/.. # for our common lwipopts
        )

set(AH_PICO_LIBS "$ENV{AH_PICO_LIBS}")

message("AH_PICO_LIBS: ${AH_PICO_LIBS}")

add_subdirectory(${AH_PICO_LIBS}/libreset libreset)
add_subdirectory(${AH_PICO_LIBS}/libhdmi libhdmi)
add_subdirectory(${AH_PICO_LIBS}/libblit libblit)
add_subdirectory(${AH_PICO_LIBS}/libconsole libconsole)
add_subdirectory(${AH_PICO_LIBS}/libtracker libtracker)

target_link_libraries(
    pico_amiga_demo
	pico_stdlib
	pico_rand
	pico_multicore
    hardware_dma
    pico_sync
	libreset
	libhtml
	libblit
	libtracker
)

pico_enable_stdio_usb(pico_amiga_demo 1)
# pico_enable_stdio_uart(pico_amiga_demo 0)

# create map/bin/hex file etc.
pico_add_extra_outputs(pico_amiga_demo)
