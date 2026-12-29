# Module bibliotheque - Sujet 1 du projet integrateur.
# Bibliotheque d'en-tetes pour l'instant : le domaine et les services
# sont dans include/uincampus/bibliotheque/.
add_library(uincampus_bibliotheque INTERFACE)
target_include_directories(uincampus_bibliotheque INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/third_party
)
target_compile_features(uincampus_bibliotheque INTERFACE cxx_std_20)
target_link_libraries(uincampus_bibliotheque INTERFACE uincampus_core)

# Application du module : uin-bibliotheque
add_executable(uin-bibliotheque app/main.cpp)
target_link_libraries(uin-bibliotheque PRIVATE uincampus_bibliotheque uincampus_options)

# Tests du module
enable_testing()
add_executable(test_bibliotheque_emprunts tests/test_emprunts.cpp)
target_link_libraries(test_bibliotheque_emprunts PRIVATE uincampus_bibliotheque uincampus_options)
add_test(NAME bibliotheque_emprunts COMMAND test_bibliotheque_emprunts)
add_executable(test_bibliotheque_catalogue tests/test_catalogue.cpp)
target_link_libraries(test_bibliotheque_catalogue PRIVATE uincampus_bibliotheque uincampus_options)
add_test(NAME bibliotheque_catalogue COMMAND test_bibliotheque_catalogue)
add_executable(test_bibliotheque_fusion tests/test_bibliotheque.cpp)
target_link_libraries(test_bibliotheque_fusion PRIVATE uincampus_bibliotheque uincampus_options)
add_test(NAME bibliotheque_fusion COMMAND test_bibliotheque_fusion)
