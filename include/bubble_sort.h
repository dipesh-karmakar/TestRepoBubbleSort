/**
 * @file    bubble_sort.h
 * @brief   Bubble sort for int32_t arrays (demo module for the AI fix pipeline).
 *
 * Written in a MISRA C:2012 friendly style: fixed-width types, no dynamic
 * memory, no recursion, single exit point, explicit status codes.
 */
#ifndef BUBBLE_SORT_H
#define BUBBLE_SORT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Result codes returned by the sort API. */
typedef enum
{
    BS_OK = 0,        /**< Operation succeeded.            */
    BS_ERR_NULL = 1,  /**< A required pointer was NULL.    */
    BS_ERR_ORDER = 2  /**< Unknown sort order requested.   */
} bs_status_t;

/** Requested sort direction. */
typedef enum
{
    BS_ASCENDING = 0,
    BS_DESCENDING = 1
} bs_order_t;

/**
 * @brief  Sort an array in place using bubble sort.
 *
 * Stops early when a full pass performs no swaps. Complexity is O(n^2)
 * worst case and O(n) for already sorted input.
 *
 * @param[in,out] data   Array to sort. Must not be NULL.
 * @param[in]     len    Number of elements (0 and 1 are valid, no-ops).
 * @param[in]     order  BS_ASCENDING or BS_DESCENDING.
 * @return BS_OK on success, BS_ERR_NULL if data is NULL,
 *         BS_ERR_ORDER if order is not a valid value.
 */
bs_status_t bubble_sort_i32(int32_t *data, size_t len, bs_order_t order);

/**
 * @brief  Check whether an array is sorted in the given order.
 *
 * @param[in] data   Array to inspect. Must not be NULL.
 * @param[in] len    Number of elements.
 * @param[in] order  BS_ASCENDING or BS_DESCENDING.
 * @return true if sorted (empty and single element arrays are sorted);
 *         false if not sorted, data is NULL, or order is invalid.
 */
bool bubble_sort_is_sorted_i32(const int32_t *data, size_t len, bs_order_t order);

#ifdef __cplusplus
}
#endif

#endif /* BUBBLE_SORT_H */
