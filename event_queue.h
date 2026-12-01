#ifndef EVENT_QUEUE_H
#define EVENT_QUEUE_H

typedef struct Event {
    int id;
    int data;
    struct Event *next;
} Event;

/* Adds an event at the end of the queue. On allocation failure, the queue is unchanged. */
void PushEvent(int id, int data);

/* Removes the oldest event and copies it to out. Returns 1 on success, 0 otherwise. */
int PopEvent(Event *out);

/* Returns the number of events currently in the queue. */
int GetEventCount(void);

/* Frees every event currently in the queue. */
void ClearEvent(void);

#endif
