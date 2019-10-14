#include <ITAIIRUtils.h>
#include <ITAException.h>

#include <fstream>

#ifdef WITH_JSON_SUPPORT
#include <libjson.h>
#endif

void ITADSP::ExportIIRCoefficientsToJSON( const std::string& sJSONFilePath, const CFilterCoefficients& oCoefficients )
{
#ifdef WITH_JSON_SUPPORT

	JSONNode jnCoefficients;
	jnCoefficients.push_back( JSONNode( "order", oCoefficients.uiOrder ) );

	JSONNode jnNumerator;
	jnNumerator.set_name( "numerator" );

	for( int i = 0; i < oCoefficients.vfNumerator.size(); i++ )
		jnNumerator.push_back( JSONNode( "b" + std::to_string( i ), oCoefficients.vfNumerator[ i ] ) );

	jnCoefficients.push_back( jnNumerator );

	JSONNode jnDenominator;
	jnDenominator.set_name( "denominator" );
	
	for( int i = 0; i < oCoefficients.vfDenominator.size(); i++ )
		jnDenominator.push_back( JSONNode( "a" + std::to_string( i + 1 ), oCoefficients.vfDenominator[i] ) );

	jnCoefficients.push_back( jnDenominator );

	jnCoefficients.push_back(JSONNode("design_algorithm", oCoefficients.iDesignAlgorithm));

	jnCoefficients.push_back(JSONNode("is_ARMA", oCoefficients.bIsARMA));




	std::ofstream fsOut( sJSONFilePath );
	fsOut << jnCoefficients.write_formatted();
	fsOut.close();

#else

	ITA_EXCEPT1( NOT_IMPLEMENTED, "Export function not implemented or no JSON support activated for ITA DSP library" );
	
#endif
}
