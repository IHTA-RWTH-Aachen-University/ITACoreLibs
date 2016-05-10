// $Id: ITACriticalSectionWin32Impl.h 2802 2012-07-11 13:09:18Z stienen $

#ifndef INCLUDE_WATCHER_ITA_CRITICALSECTION_WIN32IMPL
#define INCLUDE_WATCHER_ITA_CRITICALSECTION_WIN32IMPL

#include "ITACriticalSectionImpl.h"

#define _WIN32_WINNT 0x0500
#include <windows.h>

class ITACriticalSectionWin32Impl : public ITACriticalSectionImpl {
public:
	ITACriticalSectionWin32Impl() {
		InitializeCriticalSection((CRITICAL_SECTION*) &_cs);
	}

	~ITACriticalSectionWin32Impl() {
		EnterCriticalSection((CRITICAL_SECTION*) &_cs);
		DeleteCriticalSection((CRITICAL_SECTION*) &_cs);
	}

	bool tryenter() const {return (TryEnterCriticalSection((CRITICAL_SECTION*) &_cs) != 0);}
	void enter() const { EnterCriticalSection((CRITICAL_SECTION*) &_cs); }
	void leave() const { LeaveCriticalSection((CRITICAL_SECTION*) &_cs); }

private:
	CRITICAL_SECTION _cs;
};

#endif // INCLUDE_WATCHER_ITA_CRITICALSECTION_WIN32IMPL

