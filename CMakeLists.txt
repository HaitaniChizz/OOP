cmake_minimum_required(VERSION 3.16)

project(SoundProcessor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(sound_processor
    main.cpp

    wav/WavReader.cpp
    wav/WavWriter.cpp

    converters/Converter.cpp
    converters/MuteConverter.cpp
    converters/MixConverter.cpp
    converters/EchoConverter.cpp

    factories/MuteFactory.cpp
    factories/MixFactory.cpp
    factories/EchoFactory.cpp
    factories/FactoryRegistry.cpp

    config/ConfigParser.cpp

    processor/SoundProcessor.cpp
)

if(MSVC)
    target_compile_options(sound_processor PRIVATE /W4)
else()
    target_compile_options(sound_processor PRIVATE -Wall -Wextra -Wpedantic)
endif()