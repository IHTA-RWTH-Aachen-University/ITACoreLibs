#include <ITABase/ITAProgress.h>

ITABase::IProgressHandler::IProgressHandler( std::string sName /*= "unnamed" */ )
	: m_sName( sName )
{

}

ITABase::IProgressHandler::~IProgressHandler() 
{

}

void ITABase::IProgressHandler::SetName( const std::string& sName )
{
	m_sName = sName;
}

std::string ITABase::IProgressHandler::GetName() const
{
	return m_sName;
}

void ITABase::IProgressHandler::SetSection( const std::string& sName )
{
	m_sName = sName;
}

std::string ITABase::IProgressHandler::GetSection() const
{
	return m_sName;
}

void ITABase::IProgressHandler::SetItem( const std::string& sName )
{
	m_sName = sName;
}

std::string ITABase::IProgressHandler::GetItem() const
{
	return m_sName;
}
