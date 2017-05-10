#include <ITASpectrum.h>
#include <ITAMagnitudeSpectrum.h>
#include <ITAThirdOctaveMagnitudeSpectrum.h>
#include <ITANumericUtils.h>

#include <stdio.h>

using namespace std;

void test_third_octave_spectrum();
void test_db_to_ration();
void test_ratio_to_db();

int main( int, char** )
{
	test_third_octave_spectrum();
	cout << "-----------" << endl;

	test_db_to_ration();
	cout << "-----------" << endl;

	test_ratio_to_db();
	cout << "-----------" << endl;

	return 0;
}

void test_db_to_ration()
{
	CITAThirdOctaveMagnitudeSpectrum oTOSpectrumConvertToRatio;
	oTOSpectrumConvertToRatio.SetName( "Test unit magnitude spectrum to ratio" );

	oTOSpectrumConvertToRatio.SetIdentity();
	for( int n = 0; n < oTOSpectrumConvertToRatio.GetNumBands(); n++ )
		oTOSpectrumConvertToRatio[ n ] = db10_to_ratio( oTOSpectrumConvertToRatio[ n ] );

	oTOSpectrumConvertToRatio.SetValueUnit( "(gain)" );
	cout << oTOSpectrumConvertToRatio << endl;

	oTOSpectrumConvertToRatio.SetZero();
	for( int n = 0; n < oTOSpectrumConvertToRatio.GetNumBands(); n++ )
		oTOSpectrumConvertToRatio[ n ] = db10_to_ratio( oTOSpectrumConvertToRatio[ n ] );

	oTOSpectrumConvertToRatio.SetValueUnit( "(gain)" );
	cout << oTOSpectrumConvertToRatio << endl;
}

void test_ratio_to_db()
{
	CITAThirdOctaveMagnitudeSpectrum oTOSpectrumConvertToRatio;
	oTOSpectrumConvertToRatio.SetName( "Test unit gain spectrum to db" );
	oTOSpectrumConvertToRatio.SetValueUnit( "(gain)" );
	oTOSpectrumConvertToRatio.SetZero();

	for( int n = 0; n < oTOSpectrumConvertToRatio.GetNumBands(); n++ )
		oTOSpectrumConvertToRatio[ n ] = ratio_to_db10( oTOSpectrumConvertToRatio[ n ] );

	oTOSpectrumConvertToRatio.SetValueUnit( "dB" );

	cout << oTOSpectrumConvertToRatio << endl;
}

void test_third_octave_spectrum()
{
	CITAThirdOctaveMagnitudeSpectrum oTOSpectrumIdent;
	oTOSpectrumIdent.SetName( "Test unit magnitude spectrum" );
	oTOSpectrumIdent.SetIdentity();

	cout << "Third octave magnitude spectrum identity:" << endl;
	cout << oTOSpectrumIdent << endl;
	
	CITAThirdOctaveMagnitudeSpectrum oTOSpectrumZero;
	oTOSpectrumZero.SetName( "Test unit zero spectrum" );
	oTOSpectrumZero.SetZero();

	cout << "Third octave magnitude spectrum zero:" << endl;
	cout << oTOSpectrumZero << endl;
}
