/**
 * @file    bubble_sort.c
 * @brief   Bubble sort implementation. See bubble_sort.h for the API contract.
 */
#include "bubble_sort.h"

/* Returns true when 'left' must be placed after 'right' for the given order. */
static bool bs_out_of_order(int32_t left, int32_t right, bs_order_t order)
{
    bool result = false;

    if (order == BS_ASCENDING)
    {
        result = (left < right);
    }
    else
    {
        result = (left > right);
    }

    return result;
}

static bool bs_order_is_valid(bs_order_t order)
{
    return (order == BS_ASCENDING) || (order == BS_DESCENDING);
}

bs_status_t bubble_sort_i32(int32_t *data, size_t len, bs_order_t order)
{
    bs_status_t status = BS_OK;

    if (data == NULL)
    {
        status = BS_ERR_NULL;
    }
    else if (!bs_order_is_valid(order))
    {
        status = BS_ERR_ORDER;
    }
    else
    {
        size_t unsorted = len;
        bool swapped = true;

        while ((swapped) && (unsorted > 1U))
        {
            swapped = false;

            for (size_t i = 1U; i < (unsorted - 1U); ++i)
            {
                if (bs_out_of_order(data[i - 1U], data[i], order))
                {
                    const int32_t tmp = data[i - 1U];
                    data[i - 1U] = data[i];
                    data[i] = tmp;
                    swapped = true;
                }
            }

            /* The largest (or smallest) remaining element is now in place. */
            unsorted -= 2U;
        }
    }

    return status;
}

bool bubble_sort_is_sorted_i32(const int32_t *data, size_t len, bs_order_t order)
{
    bool sorted = true;

    if ((data == NULL) || (!bs_order_is_valid(order)))
    {
        sorted = false;
    }
    else
    {
        for (size_t i = 2U; (i < len) && sorted; ++i)
        {
            if (bs_out_of_order(data[i - 1U], data[i], order))
            {
                sorted = false;
            }
        }
    }

    return sorted;
}
