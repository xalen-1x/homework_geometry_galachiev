add_test([=[YourTest.Test]=]  [==[/home/vito/prac_c++/homework/geometry/build/test_geometry_playground]==] [==[--gtest_filter=YourTest.Test]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[YourTest.Test]=]  PROPERTIES DEF_SOURCE_LINE [==[/home/vito/prac_c++/homework/geometry/tests/playground.cpp:6]==] WORKING_DIRECTORY [==[/home/vito/prac_c++/homework/geometry/build]==] SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==] TIMEOUT 60)
set(  test_geometry_playground_TESTS YourTest.Test)
