#ifndef __TASKQUEUE_H__
#define __TASKQUEUE_H__

#include "ITANUPCTask.h"

#include <ITACriticalSection.h>
#include <ITANUPConvolution.h>
#include <functional>
#include <limits.h>
#include <queue>

// Vorwärtsdeklarationen
class CStage;

/* Ordnung auf Tasks, welche aufsteigend nach Deadline sortiert */
struct TaskOrderDeadlineAsc : public std::binary_function<Task, Task, bool>
{
	bool operator( )( const Task& T1, const Task& T2 ) const
	{
		if( T1.tDeadline < T2.tDeadline )
			return true;
		if( T1.tDeadline > T2.tDeadline )
			return false;

		// Gleiche Deadlines
		return T1.ID < T2.ID;
	}
};

/*
// Ableitung der STL priority_queue die Zugriff auf den unterliegenden Kontainer zulässt
class TaskPriorityQueue : public std::priority_queue<Task, std::vector<Task>, TaskOrderDeadlineAsc > {
public:
    // Iteratortypen (Nur konstante, damit die Queue über diesen Weg NICHT verändert werden kann)
    typedef std::vector<Task>::const_iterator const_iterator;

    // Alle Tasks löschen
    void clear();

    // Keine Tasks enthalten?
    bool empty() const;

    // Anzahl der enthaltenen Tasks zurückgeben
    size_t size() const;

    // Anfang der Queue zurückgeben
    const_iterator begin() const;

    // Ende der Queue zurückgeben
    const_iterator end() const;
};
*/

// Ableitung der STL priority_queue die Zugriff auf den unterliegenden Kontainer zulässt
class TaskPriorityQueue
{
public:
	// Iteratortypen (Nur konstante, damit die Queue über diesen Weg NICHT verändert werden kann)
	typedef std::vector<Task>::const_iterator const_iterator;

	// Alle Tasks löschen
	void clear( );

	// Keine Tasks enthalten?
	bool empty( ) const;

	// Anzahl der enthaltenen Tasks zurückgeben
	size_t size( ) const;

	// Task hineingeben
	void push( const Task& T );

	// Obersten Task entnehmen
	void pop( );

	// Obersten Task zurückgeben
	Task& top( );

	// Anfang der Queue zurückgeben
	const_iterator begin( ) const;

	// Ende der Queue zurückgeben
	const_iterator end( ) const;

private:
	std::vector<Task> c;
};

/*
    Die Klasse TaskQueue realisiert einen Kontainer in dem der Falter seine
    Berechnungsaufgaben (tasks) speichert. Intern ist der Kontainer im Form
    mehrer priority queues aufgebaut. Verschiedene Methoden erlauben das
    unterschiedliche Strategien zur Auswahl und Entnahme von Tasks.

    \note Die Klasse ist nicht Thread-safe. Absicherung muß, seitens
          der Benutzer, außerhalb der Klasse erfolgen
*/

class TaskQueue
{
public:
	// Konstruktor
	TaskQueue( );

	// Anzahl der Stufen setzen (intern Queues bereitstellen)
	void setup( unsigned int uiNumStages );

	// Alle Tasks löschen
	void clear( );

	// Keine Tasks enthalten?
	//	bool empty() const;

	// Anzahl der enthaltenen Tasks zurückgeben
	unsigned int size( ) const;

	// Neuen Task hinzufügen
	void put( Task& T );

	/* Deaktiviert: Keine Abwärtskompartibilität mehr
	    // Standard-Entnahme Funktion: Deadline vor Stufenlänge (wie bei alter Impl)
	    Task pop();
	*/

	// Entnahme eines Tasks. Ordnung: Deadline vor Stufe. Filterung möglich...
	// Rückgabe: Task vorhanden (ja/nein)
	bool getByDeadlineBeforeLevel( Task& T, int iMinLevel, int iMaxLevel = INT_MAX );

	// Zeichenkette mit Informationen über den Status zurückgeben
	std::string toString( );

private:
	unsigned int uiSize; // Gesamtanzahl enthaltener Tasks
	std::vector<TaskPriorityQueue> vtqQueues;
	ITACriticalSection csTaskQueues;
};

#endif