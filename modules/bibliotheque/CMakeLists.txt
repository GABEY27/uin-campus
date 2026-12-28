# Module bibliotheque - Sujet 1 du projet integrateur.
# Bibliotheque d'en-tetes pour l'instant : le domaine et les services
# sont dans include/uincampus/bibliotheque/.
add_library(uin_bibliotheque INTERFACE)
target_include_directories(uin_bibliotheque INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/third_party
)
target_compile_features(uin_bibliotheque INTERFACE cxx_std_20)

# Application du module : uin-bibliotheque
add_executable(uin-bibliotheque app/main.cpp)
target_link_libraries(uin-bibliotheque PRIVATE uin_bibliotheque uincampus_options)

# Tests du module
enable_testing()
add_executable(test_bibliotheque_emprunts tests/test_emprunts.cpp)
target_link_libraries(test_bibliotheque_emprunts PRIVATE uin_bibliotheque uincampus_options)
add_test(NAME bibliotheque_emprunts COMMAND test_bibliotheque_emprunts)
