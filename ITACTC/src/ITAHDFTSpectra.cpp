#include "ITAHDFTSpectra.h"

#include <ITAAudiofileWriter.h>
#include <ITAFFT.h>
#include <ITAFilesystemUtils.h>
#include <ITAHDFTSpectrum.h>
#include <ITASampleFrame.h>
#include <ITAStringUtils.h>

ITAHDFTSpectra::ITAHDFTSpectra( const double dSampleRate, const int iNumChannels, const int iDFTSize, const bool bZeroInit/*=true*/ )
{
	if( iNumChannels < 1 )
		ITA_EXCEPT1( INVALID_PARAMETER, "At least one DFT channel must be used" );
	if( iDFTSize < 1 )
		ITA_EXCEPT1( INVALID_PARAMETER, "Invalid DFT size" );

	for( int i=0; i<iNumChannels; i++ )
		m_vpSpectra.push_back( new ITAHDFTSpectrum( dSampleRate, iDFTSize, bZeroInit ) );
}

ITAHDFTSpectra::ITAHDFTSpectra( const std::vector< ITAHDFTSpectrum* >& vpSpectrumVec )
{
	if( vpSpectrumVec.size() == 0 )
		ITA_EXCEPT1( INVALID_PARAMETER, "At least one DFT channel must be used" );

	for( size_t i=0; i<vpSpectrumVec.size(); i++ )
	{
		const ITAHDFTSpectrum* pSpectrum( vpSpectrumVec[i] );
		if( pSpectrum->getDFTSize() <= 0 )
			ITA_EXCEPT1( INVALID_PARAMETER, "Invalid DFT size in spectrum number " + IntToString( int(i) ) );

		if( pSpectrum->getSamplerate() <= 0 )
			ITA_EXCEPT1( INVALID_PARAMETER, "Invalid sampling rate in spectrum number " + IntToString( int(i) ) );

		m_vpSpectra.push_back( new ITAHDFTSpectrum( pSpectrum ) ); // copy
	}
}

ITAHDFTSpectra::~ITAHDFTSpectra()
{
	for( size_t i=0; i<m_vpSpectra.size(); i++ )
		delete m_vpSpectra[i];
}

void ITAHDFTSpectra::CopyFrom(const ITAHDFTSpectra *otherSpectra)
{
	int iNumChannels=otherSpectra->GetNumChannels();
	
	m_vpSpectra.clear();
	
	for( int i=0; i<iNumChannels; i++ )
	{
        //ITAHDFTSpectrum* tempSpectrum = new ITAHDFTSpectrum(double(otherSpectra->GetSampleRate()),int(otherSpectra->GetDFTSize()));
        ITAHDFTSpectrum* tempSpectrum = new ITAHDFTSpectrum((*otherSpectra)[i]);
        //tempSpectrum->copyFrom((*otherSpectra)[i]);
		m_vpSpectra.push_back(tempSpectrum);
	}
}

void ITAHDFTSpectra::SetUnity()
{
	for( size_t i=0; i<m_vpSpectra.size(); i++ )
	{
		ITAHDFTSpectrum* pSpectrum( m_vpSpectra[i] );
		pSpectrum->SetUnity();
	}
}

void ITAHDFTSpectra::SetZero()
{
	for( size_t i=0; i<m_vpSpectra.size(); i++ )
	{
		ITAHDFTSpectrum* pSpectrum( m_vpSpectra[i] );
		pSpectrum->mul( 0.0f );
	}
}


void ITAHDFTSpectra::Export( const std::string& sFilePath, bool bNormalize/*=false*/ ) const
{
	ITASampleFrame sfTargetData( GetNumChannels(), GetDFTSize()-1, true );
	ITASampleBuffer sbSourceData( GetDFTSize(), true ); // local copy

	ITAFFT ifft( ITAFFT::IFFT_C2R, sfTargetData.GetLength(), sbSourceData.GetData(), sfTargetData[0].GetData() );

	for( int i=0; i<GetNumChannels(); i++ )
	{
		// Make local copy of input (will be destroyed by in-place FFT)
		sbSourceData.write( m_vpSpectra[i]->data(), sbSourceData.GetLength() );
		float* fIn = sbSourceData.GetData();
		float* fOut = sfTargetData[i].GetData();
		ifft.execute( fIn, fOut );
	}

	// Normalize after IFFT
	sfTargetData.div_scalar( float( sfTargetData.length() ) );
	if( bNormalize ) sfTargetData.normalize();
	
	std::string sFilePathComplete = sFilePath;
	if( getFilenameSuffix( sFilePath ).empty() )
		sFilePathComplete += ".wav";

	writeAudiofile( correctPath( sFilePathComplete ), &sfTargetData, GetSampleRate(), ITAQuantization::ITA_FLOAT );

	return;
}

int ITAHDFTSpectra::GetNumChannels() const
{
	return int( m_vpSpectra.size() );
}

int ITAHDFTSpectra::GetDFTSize() const
{
	return m_vpSpectra[0]->getDFTSize();
}

double ITAHDFTSpectra::GetSampleRate() const
{
	return m_vpSpectra[0]->getSamplerate();
}

void ITAHDFTSpectra::add( const ITAHDFTSpectra* pSource )
{
	if( GetNumChannels() != pSource->GetNumChannels() )
		ITA_EXCEPT1( INVALID_PARAMETER, "Channel number mismatch" );

	for( int i=0; i<GetNumChannels(); i++ )
	{
		ITAHDFTSpectrum* pSpectrum( m_vpSpectra[i] );
		const ITAHDFTSpectrum* pSourceSpectrum( (*pSource)[i] );
		pSpectrum->add( pSourceSpectrum );
	}

	return;
}

void ITAHDFTSpectra::sub( const ITAHDFTSpectra* pSource )
{
	if( GetNumChannels() != pSource->GetNumChannels() )
		ITA_EXCEPT1( INVALID_PARAMETER, "Channel number mismatch" );

	for( int i=0; i<GetNumChannels(); i++ )
	{
		ITAHDFTSpectrum* pSpectrum( m_vpSpectra[i] );
		const ITAHDFTSpectrum* pSourceSpectrum( (*pSource)[i] );
		pSpectrum->sub( pSourceSpectrum );
	}

	return;
}

void ITAHDFTSpectra::mul( const ITAHDFTSpectra* pSource )
{
	if( GetNumChannels() != pSource->GetNumChannels() )
		ITA_EXCEPT1( INVALID_PARAMETER, "Channel number mismatch" );

	for( int i=0; i<GetNumChannels(); i++ )
	{
		ITAHDFTSpectrum* pSpectrum( m_vpSpectra[i] );
		const ITAHDFTSpectrum* pSourceSpectrum( (*pSource)[i] );
		pSpectrum->mul( pSourceSpectrum );
	}

	return;
}

void ITAHDFTSpectra::mul_conj( const ITAHDFTSpectra* pSource )
{
	if( GetNumChannels() != pSource->GetNumChannels() )
		ITA_EXCEPT1( INVALID_PARAMETER, "Channel number mismatch" );

	for( int i=0; i<GetNumChannels(); i++ )
	{
		ITAHDFTSpectrum* pSpectrum( m_vpSpectra[i] );
		const ITAHDFTSpectrum* pSourceSpectrum( (*pSource)[i] );
		pSpectrum->mul( pSourceSpectrum );
	}

	return;
}

void ITAHDFTSpectra::mul_scalar( double )
{
	ITA_EXCEPT0( NOT_IMPLEMENTED );
}

void ITAHDFTSpectra::div( const ITAHDFTSpectra* pSource )
{
	if( GetNumChannels() != pSource->GetNumChannels() )
		ITA_EXCEPT1( INVALID_PARAMETER, "Channel number mismatch" );

	for( int i=0; i<GetNumChannels(); i++ )
	{
		ITAHDFTSpectrum* pSpectrum( m_vpSpectra[i] );
		const ITAHDFTSpectrum* pSourceSpectrum( (*pSource)[i] );
		pSpectrum->div( pSourceSpectrum );
	}

	return;
}

const ITAHDFTSpectrum* ITAHDFTSpectra::operator[]( const int iIdx ) const
{
	return m_vpSpectra[iIdx];
}
ITAHDFTSpectrum* ITAHDFTSpectra::operator[]( const int iIdx )
{
	return m_vpSpectra[iIdx];
}
