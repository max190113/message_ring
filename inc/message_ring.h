#ifndef MESSAGE_RING_H
#define MESSAGE_RING_H 

#include <stdint.h>
#include <stdlib.h>

typedef struct _msg_ring_t* msg_ring_t;

typedef int (find_frame_func_t* )(uint8_t* buffer, size_t* frame_start_index, size_t* frame_length, void* context);

/**
 * @brief Creates a message ring
 * 
 * @param capacity 
 * @param find_valid_frame_func 
 * @param context 
 * @return msg_ring_t 
 */
msg_ring_t msg_ring_create(size_t capacity, find_frame_func_t* find_valid_frame_func, void* context);

/**
 * @brief Destroys a message ring
 * 
 * @param ring 
 */
void msg_ring_destroy(msg_ring_t ring);

/**
 * @brief Returns the capacity of a message ring
 * 
 * @param ring 
 * @return size_t 
 */
size_t msg_ring_get_capacity(msg_ring_t ring);

/**
 * @brief Pushes a message into a message ring
 * 
 * @param ring 
 * @param message 
 * @param len the length of the message in bytes
 * @param wait_ms The time to wait for a free space in the ring
 *                  If wait_ms is 0, then the function will return immediately
                    If wait_ms is -1, then the function will wait indefinitely
                    If wait_ms is > 0, then the function will wait for the specified number of milliseconds
 * @retval 0 Success
 * @retval -1 Failed to push message
 */
int msg_ring_push(msg_ring_t ring, void* message, size_t len, int wait_ms);

/**
 * @brief Pop a message from the ring.
 *
 * @param ring The ring to pop from.
 * @param message The message to pop.
 * @param len The length of the message.
 * @param wait_ms The number of milliseconds to wait before returning.
 *                  If wait_ms is 0, then this function will not block.
                    If wait_ms is -1, then this function will block indefinitely.
                    If wait_ms is > 0, then this function will block for that number of milliseconds.
 * @retval 0 Success
 * @retval -1 Failed to pop message
 */
int msg_ring_pop(msg_ring_t ring, void* message, size_t* len, int wait_ms);

/**
 * @brief Pop a message from the ring but don't delete it
 * 
 * @param ring The ring to pop from
 * @param message The message to pop
 * @param len The length of the message
 * @retval 0 Success
 * @retval -1 Failed to pop message, or ring is empty
 */
int msg_ring_peak(msg_ring_t ring, void* message, size_t* len);

/**
 * @brief Check if the ring is empty
 *
 * @param ring The ring to check
 * @return 1 if the ring is empty, 0 otherwise
 */
int msg_ring_is_empty(msg_ring_t ring);

/**
 * @brief Check if the ring is full
 *
 * @param ring The ring to check
 * @return 1 if the ring is full, 0 otherwise
 */
int msg_ring_is_full(msg_ring_t ring);

/**
 * @brief Get number of free space in the ring
 * 
 */
size_t msg_ring_get_free_size(msg_ring_t ring);

#endif  // MESSAGE_RING_H
