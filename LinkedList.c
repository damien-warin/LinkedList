/*
 * LinkedList.c
 *
 *  Created on: 6 nov. 2020
 *      Author: damien
 */


#include "LinkedList.h"
#include <malloc.h>
#include <string.h>
#include <stdbool.h>

struct ListCell
{
	void *value;
	struct ListCell *next;
};

struct ListCell *ListCell_new(void *value)
{
	struct ListCell *self = calloc(sizeof(struct ListCell), 1);
	self->value = value;
	return self;
}

void ListCell_free(struct ListCell *self)
{
	if(self->next != NULL)
		ListCell_free(self->next);
	free(self);
}

void ListCell_set_next(struct ListCell *self, struct ListCell *nextcell)
{
	if(self->next != NULL)
	{
		if(nextcell != NULL)
			ListCell_set_next(nextcell, self->next);
	}
	self->next = nextcell;
}

struct LinkedList *LinkedList_new(void)
{
	struct LinkedList *self = malloc(sizeof(struct LinkedList));
	if(self != NULL)
		LinkedList_init(self);
	return self;
}

void LinkedList_init(struct LinkedList *self)
{
	memset(self, 0, sizeof(struct LinkedList));
}

void LinkedList_empty(struct LinkedList *self)
{
	if(self->cells != NULL)
		ListCell_free(self->cells);
	self->cells = NULL;
	self->last = NULL;
	self->count = 0;
}

void LinkedList_finalize(struct LinkedList *self)
{
	LinkedList_empty(self);
}

void LinkedList_free(struct LinkedList *self)
{
	LinkedList_finalize(self);
	free(self);
}

size_t LinkedList_get_count(struct LinkedList *self)
{
	return self->count;
}

void LinkedList_do_to_all(struct LinkedList *self, void (*func)(void*, void*), void *arg)
{
	if(func == NULL)
		return;
	struct ListCell *cell = self->cells;
	while(cell != NULL)
	{
		func(cell->value, arg);
		cell = cell->next;
	}
}

void *LinkedList_remove_with_compare_func(struct LinkedList *self, int (*func)(void*, void*), void *value)
{
	void *return_value = NULL;
	int ret_compare = -1;
	if(func == NULL || value == NULL)
		return return_value;
	struct ListCell *cell = self->cells, *prev = NULL;
	while(cell != NULL)
	{
		if((ret_compare = func(cell->value, value)) != 0)
		{
			prev = cell;
			cell = cell->next;
		}
		else
			break;
	}
	if(cell != NULL && ret_compare == 0)
	{
		return_value = cell->value;
		if(prev == NULL)//Cell found is first cell;
			self->cells = cell->next;
		else
			prev->next = cell->next;
		if(self->last == cell)
			self->last = cell->next;
		ListCell_set_next(cell, NULL);
		ListCell_free(cell);
		self->count--;
	}
	return return_value;
}

void LinkedList_remove(struct LinkedList *self, void *value)
{
	struct ListCell *cell = self->cells, *prev = NULL;
	while(cell != NULL)
	{
		if(cell->value != value)
		{
			prev = cell;
			cell = cell->next;
		}
		else
			break;
	}
	if(cell != NULL && cell->value == value)
	{
		if(prev == NULL)//Cell found is first cell;
			self->cells = cell->next;
		else
			prev->next = cell->next;
		if(self->last == cell)
			self->last = cell->next;
		ListCell_set_next(cell, NULL);
		ListCell_free(cell);
		self->count--;
	}
}

void LinkedList_append(struct LinkedList *self, void *value)
{
	struct ListCell *cell = ListCell_new(value);
	if(self->last != NULL)
		ListCell_set_next(self->last, cell);
	else
		self->cells = cell;
	self->last = cell;
	self->count++;
}

void LinkedList_prepend(struct LinkedList *self, void *value)
{
	struct ListCell *cell = ListCell_new(value);
	ListCell_set_next(cell, self->cells);
	self->cells = cell;
	if(self->last == NULL)
		self->last = cell;
	self->count++;
}

LinkedListIterator *LinkedListIterator_new(LinkedList *list)
{
	LinkedListIterator *self = malloc(sizeof(LinkedListIterator));
	if(self != NULL)
	{
		LinkedListIterator_init(self, list);
	}
	return self;
}

void LinkedListIterator_init(LinkedListIterator *self, LinkedList *list)
{
	self->list = list;
	self->current = NULL;
}

bool LinkedListIterator_is_eol(LinkedListIterator *self)
{
	if(self->list == NULL)
		return true;
	if(self->current == NULL && self->list->cells != NULL)
		return false;
	if(self->current == self->list->last)
		return true;
	return false;
}

void LinkedListIterator_go_to_next(LinkedListIterator *self)
{
	if(self->list == NULL)
		return;
	if(self->current == NULL)
		self->current = self->list->cells;
	else
		self->current = self->current->next;
}

void *LinkedListIterator_get_current_value(LinkedListIterator *self)
{
	if(self->list == NULL || self->current == NULL)
		return NULL;
	return self->current->value;
}

void LinkedListIterator_finalize(LinkedListIterator *self)
{

}

void LinkedListIterator_free(LinkedListIterator *self)
{
	LinkedListIterator_finalize(self);
	free(self);
}
