/*
 * LinkedList.h
 *
 *  Created on: 6 nov. 2020
 *      Author: damien
 */

#ifndef LINKEDLIST_H_
#define LINKEDLIST_H_

#include <stdlib.h>

struct ListCell;
typedef struct ListCell ListCell;

struct LinkedList
{
	struct ListCell *cells;
	struct ListCell *last;
	size_t count;
};

typedef struct LinkedList LinkedList;

typedef struct LinkedListIterator
{
	LinkedList *list;
	ListCell *current;
}LinkedListIterator;

#include <LinkedList.proto.h>

#endif /* LINKEDLIST_H_ */
