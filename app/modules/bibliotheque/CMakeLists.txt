add_library(uincampus_bibliotheque
    src/isbn.cpp
    src/ouvrage.cpp
    src/exemplaire.cpp)

target_include_directories(uincampus_bibliotheque PUBLIC include)
target_link_libraries(uincampus_bibliotheque
    PUBLIC  uincampus_core
    PRIVATE uincampus_options)

