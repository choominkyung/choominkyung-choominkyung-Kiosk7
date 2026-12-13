# Visual Studio에서 '폴더 열기'(깃허브 저장소 열기)로 열어도 바로 실행할 수 있게 하는 빌드 설정
cmake_minimum_required(VERSION 3.10)
project(Kiosk7 C)

add_executable(kiosk
    main.c util.c allergy.c menu_data.c filter.c
    cart.c payment.c sort.c order.c
    kiosk.h)

# Visual Studio 컴파일러: 한글 문자열이 깨지지 않게 UTF-8로 컴파일
if(MSVC)
    target_compile_options(kiosk PRIVATE /utf-8)
endif()

# 프로그램은 실행 폴더에서 menu.txt를 찾으므로, 빌드할 때 실행 파일 옆에 복사한다
configure_file(${CMAKE_CURRENT_SOURCE_DIR}/menu.txt ${CMAKE_CURRENT_BINARY_DIR}/menu.txt COPYONLY)
add_custom_command(TARGET kiosk POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_CURRENT_SOURCE_DIR}/menu.txt $<TARGET_FILE_DIR:kiosk>)
