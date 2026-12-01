#include "../event_queue.h"

#include <stdio.h>

static int failures;

#define CHECK(condition)                                                    \
    do {                                                                    \
        if (!(condition)) {                                                 \
            printf("FAIL: %s (line %d)\n", #condition, __LINE__);           \
            ++failures;                                                     \
        }                                                                   \
    } while (0)

int main(void)
{
    Event event;

    CHECK(GetEventCount() == 0);
    CHECK(PopEvent(&event) == 0);
    CHECK(PopEvent(NULL) == 0);

    PushEvent(1, 10);
    PushEvent(2, 20);
    PushEvent(3, 30);
    CHECK(GetEventCount() == 3);

    CHECK(PopEvent(&event) == 1);
    CHECK(event.id == 1 && event.data == 10 && event.next == NULL);
    CHECK(GetEventCount() == 2);

    CHECK(PopEvent(&event) == 1);
    CHECK(event.id == 2 && event.data == 20);
    CHECK(GetEventCount() == 1);

    CHECK(PopEvent(&event) == 1);
    CHECK(event.id == 3 && event.data == 30);
    CHECK(GetEventCount() == 0);
    CHECK(PopEvent(&event) == 0);

    PushEvent(4, 40);
    PushEvent(5, 50);
    CHECK(GetEventCount() == 2);
    ClearEvent();
    CHECK(GetEventCount() == 0);
    CHECK(PopEvent(&event) == 0);
    ClearEvent();

    if (failures == 0) {
        printf("All tests passed.\n");
    }
    return failures == 0 ? 0 : 1;
}
