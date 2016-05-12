#include <ITASoundSamplePool.h>
#include "ITASoundSamplePoolImpl.h"

ITASoundSamplePool* ITASoundSamplePool::Create(int iMaxNumberOfChannels, double dSamplerate )
{
	return new ITASoundSamplePoolImpl(iMaxNumberOfChannels, dSamplerate);
}
