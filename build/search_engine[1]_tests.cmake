add_test([=[TestCaseInvertedIndex.TestBasicList]=]  D:/Skillbox/search_engine/search_engine_1.0/build/search_engine.exe [==[--gtest_filter=TestCaseInvertedIndex.TestBasicList]==] --gtest_also_run_disabled_tests)
set_tests_properties([=[TestCaseInvertedIndex.TestBasicList]=]  PROPERTIES WORKING_DIRECTORY D:/Skillbox/search_engine/search_engine_1.0/build SKIP_REGULAR_EXPRESSION [==[\[  SKIPPED \]]==])
set(  search_engine_TESTS TestCaseInvertedIndex.TestBasicList)
