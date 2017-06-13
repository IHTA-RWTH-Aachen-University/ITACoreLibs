#include <ITAMagnitudeSpectrum.h>
#include <ITAConstants.h>

#include <numeric>
#include <limits>

CITAMagnitudeSpectrum::CITAMagnitudeSpectrum( const int nNumBands )
	: CITASpectrum( nNumBands )
{
	SetValueUnit( "dB" );
}

std::vector< float > CITAMagnitudeSpectrum::GetMagnitudesCopy() const
{
	return CITASpectrum::GetValuesCopy();
}

const std::vector< float >& CITAMagnitudeSpectrum::GetMagnitudes() const
{
	return CITASpectrum::GetValues();
}

void CITAMagnitudeSpectrum::SetMagnitudes( const std::vector< float >& vfMagnitudes )
{
	CITASpectrum::SetValues( vfMagnitudes );
}

void CITAMagnitudeSpectrum::SetMagnitude( const int iFrequencyBandIndex, const float fMagnitudeValue )
{
	CITASpectrum::SetValue( iFrequencyBandIndex, fMagnitudeValue );
}

void CITAMagnitudeSpectrum::SetIdentity()
{
	std::fill( m_vfValues.begin(), m_vfValues.end(), 0.0f );
}

void CITAMagnitudeSpectrum::SetZero()
{
	std::fill( m_vfValues.begin(), m_vfValues.end(), -std::numeric_limits< float >::infinity() );
}

bool CITAMagnitudeSpectrum::IsIdentity() const
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
	{
		if( m_vfValues[ n ] != 0.0f )
			return false;
	}

	return true;
}

bool CITAMagnitudeSpectrum::IsZero() const
{
	for( size_t n = 0; n < m_vfValues.size(); n++ )
	{
		if( m_vfValues[ n ] != -std::numeric_limits< float >::infinity() )
			return false;
	}

	return true;
}
