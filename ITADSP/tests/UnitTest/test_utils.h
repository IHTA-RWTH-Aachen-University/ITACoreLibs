/*
 * ----------------------------------------------------------------
 *
 *		ITA Base
 *		(c) Copyright Institute of Technical Acoustics (ITA)
 *		RWTH Aachen University, Germany
 *
 * ----------------------------------------------------------------
 *				    ____  __________  _______
 *				   //  / //__   ___/ //  _   |
 *				  //  /    //  /    //  /_|  |
 *				 //  /    //  /    //  ___   |
 *				//__/    //__/    //__/   |__|
 *
 * ----------------------------------------------------------------
 *
 *
 *
 */

#ifndef IW_ITA_DSP_UNIT_TEST_UTILS
#define IW_ITA_DSP_UNIT_TEST_UTILS

#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_translate_exception.hpp>
#include <catch2/generators/catch_generators_all.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>
// #include <fakeit.hpp>
#include <ITAException.h>
#include <exception>
#include <fstream>
#include <limits>


CATCH_TRANSLATE_EXCEPTION( const ITAException& ex )
{
	return ex.ToString( );
}


template<typename T>
T gain_to_db( const T& gain )
{
	return 20 * std::log10( gain );
}
template<typename T>
std::vector<T> gain_to_db( const std::vector<T>& gain_vector )
{
	auto output = std::vector<T>( gain_vector.size( ) );
	for( int i = 0; i < output.size( ); i++ )
		output[i] = gain_to_db( gain_vector[i] );
	return output;
}
template<typename T>
T db_to_gain( const T& gain )
{
	return std::pow( 10, gain / 20.0 );
}
template<typename T>
std::vector<T> db_to_gain_vector( const std::vector<T>& db_vector )
{
	auto output = std::vector<T>( db_vector.size( ) );
	for( int i = 0; i < output.size( ); i++ )
		output[i] = db_to_gain( db_vector[i] );
	return output;
}

template<typename T>
std::vector<T> read_result_file( std::string filename )
{
	filename = std::string( ITADSP_TEST_RESOURCE_DIR ) + "/" + filename;

	std::vector<T> result;
	std::ifstream file( filename, std::ios::binary );

	if( !file.is_open( ) )
	{
		throw std::runtime_error( "Could not open file: " + std::string( filename ) );
	}

	T value;
	while( file >> value )
	{
		result.push_back( value );
	}

	return result;
}

template<typename T>
void test_vectors_equal( const std::vector<T>& actual, const std::vector<T>& expected, const float epsilon = 1e-6f )
{
	INFO( "Actual: " << Catch::Detail::stringify( actual ) );
	INFO( "Expected: " << Catch::Detail::stringify( expected ) );

	REQUIRE( actual.size( ) == expected.size( ) );

	for( size_t i = 0; i < actual.size( ); i++ )
	{
		CHECK_THAT( actual[i], Catch::Matchers::WithinAbs( expected[i], epsilon ) );
	}
}

template<typename T>
void test_db_vector_equal_db( const std::vector<T>& actual_db, const std::vector<T>& expected_db, const float epsilon_db = 1.0f )
{
	INFO( "Actual: " << Catch::Detail::stringify( actual_db ) );
	INFO( "Expected: " << Catch::Detail::stringify( expected_db ) );

	REQUIRE( actual_db.size( ) == expected_db.size( ) );

	for( size_t i = 0; i < actual_db.size( ); i++ )
	{
		CHECK_THAT( actual_db[i], Catch::Matchers::WithinAbs( expected_db[i], epsilon_db ) );
	}
}

template<typename T>
void test_gain_vector_equal_db( const std::vector<T>& actual, const std::vector<T>& expected, const float epsilon_db = 1.0f )
{
	const std::vector<T> actual_db   = gain_to_db( actual );
	const std::vector<T> expected_db = gain_to_db( expected );
	test_db_vector_equal_db( actual_db, expected_db, epsilon_db );
}

#endif // IW_ITA_DSP_UNIT_TEST_UTILS
