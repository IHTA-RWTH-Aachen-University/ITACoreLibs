#include <ITAMagnitudeSpectrum.h>
#include <ITAConstants.h>

#include <numeric>
#include <limits>

using namespace ITABase;

CMagnitudeSpectrum::CMagnitudeSpectrum( const int nNumBands )
	: CITASpectrum( nNumBands )
{
}

std::vector< float > CMagnitudeSpectrum::GetMagnitudesCopy() const
{
	return CITASpectrum::GetValuesCopy();
}

const std::vector< float >& CMagnitudeSpectrum::GetMagnitudes() const
{
	return CITASpectrum::GetValues();
}

void CMagnitudeSpectrum::SetMagnitudes( const std::vector< float >& vfMagnitudes )
{
	CITASpectrum::SetValues( vfMagnitudes );
}

void CMagnitudeSpectrum::SetMagnitude( const int iFrequencyBandIndex, const float fMagnitudeValue )
{
	CITASpectrum::SetValue( iFrequencyBandIndex, fMagnitudeValue );
}

// ----- ----------- -------------------

CDecibelMagnitudeSpectrum::CDecibelMagnitudeSpectrum( const int iNumBands )
	: CMagnitudeSpectrum( iNumBands )
{
	CITASpectrum::SetValueUnit( "dB" );
}

CDecibelMagnitudeSpectrum::~CDecibelMagnitudeSpectrum()
{

}

void CDecibelMagnitudeSpectrum::SetIdentity()
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
		m_vfValues[ n ] = 0;
}

void CDecibelMagnitudeSpectrum::SetZero()
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
		m_vfValues[ n ] = -std::numeric_limits< float >::infinity();
}

bool CDecibelMagnitudeSpectrum::IsIdentity() const
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
	{
		if( m_vfValues[ n ] != 0.0f )
			return false;
	}

	return true;
}

bool CDecibelMagnitudeSpectrum::IsZero() const
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
	{
		if( m_vfValues[ n ] != -std::numeric_limits< float >::infinity() )
			return false;
	}

	return true;
}

// ----- ----------- -------------------

CGainMagnitudeSpectrum::CGainMagnitudeSpectrum( const int iNumBands )
	: CMagnitudeSpectrum( iNumBands )
{
	CITASpectrum::SetValueUnit( "gain" );
}

CGainMagnitudeSpectrum::~CGainMagnitudeSpectrum()
{

}

void CGainMagnitudeSpectrum::SetIdentity()
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
		m_vfValues[ n ] = 1.0f;
}

void CGainMagnitudeSpectrum::SetZero()
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
		m_vfValues[ n ] = 0.0f;
}

bool CGainMagnitudeSpectrum::IsIdentity() const
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
	{
		if( m_vfValues[ n ] != 1.0f )
			return false;
	}

	return true;
}

bool CGainMagnitudeSpectrum::IsZero() const
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
	{
		if( m_vfValues[ n ] != 0.0f )
			return false;
	}

	return true;
}
