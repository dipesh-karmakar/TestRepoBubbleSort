#include <stdio.h>

#include "bubble_sort.h"

int main(void)
{
    int32_t data[] = {64, 34, 25, 12, 22, 11, 90};
    const size_t len = sizeof(data) / sizeof(data[0]);

    const bs_status_t status = bubble_sort_i32(data, len, BS_ASCENDING);

    if (status == BS_OK)
    {
        for (size_t i = 0U; i < len; ++i)
        {
            (void)printf("%d ", (int)data[i]);
        }
        (void)printf("\n");
    }

    return (status == BS_OK) ? 0 : 1;
}
