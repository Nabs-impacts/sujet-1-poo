add_library(uincampus_bibliotheque
    src/isbn.cpp
    src/ouvrage.cpp
    src/exemplaire.cpp
    src/bibliotheque.cpp
    src/recherche.cpp
    src/persistance_csv.cpp)

target_include_directories(uincampus_bibliotheque PUBLIC include)
target_link_libraries(uincampus_bibliotheque
    PUBLIC  uincampus_core
    PRIVATE uincampus_options)

add_executable(uin-bibliotheque app/main.cpp)
target_link_libraries(uin-bibliotheque PRIVATE uincampus_bibliotheque uincampus_options)

add_executable(uincampus_bibliotheque_verification verification/verification.cpp)
target_link_libraries(uincampus_bibliotheque_verification PRIVATE uincampus_bibliotheque uincampus_options)

