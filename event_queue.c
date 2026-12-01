#include "event_queue.h"

#include <stdlib.h>

static Event *queue_head;
static Event *queue_tail;
static int queue_count;

void PushEvent(int id, int data)
{
    Event *event = (Event *)malloc(sizeof(*event));

    /* The required API has no error return; leave the queue unchanged on failure. */
    if (event == NULL) {
        return;
    }

    event->id = id;
    event->data = data;
    event->next = NULL;

    if (queue_tail == NULL) {
        queue_head = event;
    } else {
        queue_tail->next = event;
    }
    queue_tail = event;
    ++queue_count;
}

int PopEvent(Event *out)
{
    Event *event;

    if (out == NULL || queue_head == NULL) {
        return 0;
    }

    event = queue_head;
    out->id = event->id;
    out->data = event->data;
    out->next = NULL;

    queue_head = event->next;
    if (queue_head == NULL) {
        queue_tail = NULL;
    }

    free(event);
    --queue_count;
    return 1;
}

int GetEventCount(void)
{
    return queue_count;
}

void ClearEvent(void)
{
    Event *event = queue_head;

    while (event != NULL) {
        Event *next = event->next;
        free(event);
        event = next;
    }

    queue_head = NULL;
    queue_tail = NULL;
    queue_count = 0;
}
