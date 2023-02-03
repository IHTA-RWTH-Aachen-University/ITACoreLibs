add_executable (
    ITABaseUnitTest
		ITABaseTestUtils.h
		ITABaseUnitTestPiesewisePolynomials.cpp
		)


target_include_directories (ITABaseUnitTest PRIVATE ${FakeIt_SOURCE_DIR}/single_header/catch)

target_link_libraries (ITABaseUnitTest PRIVATE Catch2::Catch2WithMain ITABase::ITABase)

target_compile_features (ITABaseUnitTest PUBLIC cxx_std_17)

set_property (TARGET ITABaseUnitTest PROPERTY FOLDER "UnitTest/ITACoreLibs/ITABase")

set_property (TARGET Catch2 Catch2WithMain PROPERTY FOLDER "external_libs")
