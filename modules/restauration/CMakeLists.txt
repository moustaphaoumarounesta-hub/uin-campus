cmake_minimum_required(VERSION 3.20)
project(uin_restauration LANGUAGES CXX)

add_library(uincampus_restauration
    src/Montant.cpp
    src/Carte.cpp
  src/StockageCsv.cpp
  src/GestionnaireCartes.cpp
)

target_include_directories(uincampus_restauration 
    PUBLIC include
)

target_compile_features(uincampus_restauration PUBLIC cxx_std_20)
target_compile_options(uincampus_restauration PRIVATE -Wall -Wextra)

add_executable(uin-restauration
    app/main.cpp
)

target_link_libraries(uin-restauration
    PRIVATE uincampus_restauration
)

target_compile_options(uin-restauration PRIVATE -Wall -Wextra)
enable_testing()
add_executable(uin-restauration-tests tests/test_restauration.cpp)
target_link_libraries(uin-restauration-tests PRIVATE uincampus_restauration)
add_test(NAME restauration_tests COMMAND uin-restauration-tests)
