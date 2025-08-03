#ifndef MESSAGE_RING_PORTING_H
#define MESSAGE_RING_PORTING_H

#include <stdint.h>
#include "FreeRTOS.h"
#include "semphr.h"
#include "task.h"

/**
 * @brief Mutex type encapsulation
 */
typedef SemaphoreHandle_t msg_ring_mutex_t;

/**
 * @brief Semaphore type encapsulation
 */
typedef SemaphoreHandle_t msg_ring_sem_t;

/**
 * @brief Memory allocation function encapsulation
 */
#define msg_ring_malloc pvPortMalloc

/**
 * @brief Memory deallocation function encapsulation
 */
#define msg_ring_free vPortFree

/**
 * @brief Initialize a mutex
 * 
 * @param mutex Pointer to the mutex to initialize
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_mutex_init(msg_ring_mutex_t* mutex) {
    *mutex = xSemaphoreCreateMutex();
    return (*mutex != NULL) ? 0 : -1;
}

/**
 * @brief Lock a mutex
 * 
 * @param mutex Pointer to the mutex to lock
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_mutex_lock(msg_ring_mutex_t* mutex) {
    BaseType_t result = xSemaphoreTake(*mutex, portMAX_DELAY);
    return (result == pdTRUE) ? 0 : -1;
}

/**
 * @brief Unlock a mutex
 * 
 * @param mutex Pointer to the mutex to unlock
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_mutex_unlock(msg_ring_mutex_t* mutex) {
    BaseType_t result = xSemaphoreGive(*mutex);
    return (result == pdTRUE) ? 0 : -1;
}

/**
 * @brief Destroy a mutex
 * 
 * @param mutex Pointer to the mutex to destroy
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_mutex_destroy(msg_ring_mutex_t* mutex) {
    if (*mutex != NULL) {
        vSemaphoreDelete(*mutex);
        *mutex = NULL;
    }
    return 0;
}

/**
 * @brief Initialize a semaphore
 * 
 * @param sem Pointer to the semaphore to initialize
 * @param value Initial value of the semaphore
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_sem_init(msg_ring_sem_t* sem, unsigned int value) {
    *sem = xSemaphoreCreateCounting(UINT_MAX, value);
    return (*sem != NULL) ? 0 : -1;
}

/**
 * @brief Wait on a semaphore (blocking)
 * 
 * @param sem Pointer to the semaphore to wait on
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_sem_wait(msg_ring_sem_t* sem) {
    BaseType_t result = xSemaphoreTake(*sem, portMAX_DELAY);
    return (result == pdTRUE) ? 0 : -1;
}

/**
 * @brief Try to wait on a semaphore (non-blocking)
 * 
 * @param sem Pointer to the semaphore to try waiting on
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_sem_trywait(msg_ring_sem_t* sem) {
    BaseType_t result = xSemaphoreTake(*sem, 0);
    return (result == pdTRUE) ? 0 : -1;
}

/**
 * @brief Wait on a semaphore with timeout
 * 
 * @param sem Pointer to the semaphore to wait on
 * @param timeout_ms Timeout in milliseconds
 *               - < 0: Wait indefinitely
 *               - = 0: Non-blocking (try wait)
 *               - > 0: Wait for specified milliseconds
 * @return int 0 on success, error code on failure or timeout
 */
static inline int msg_ring_sem_timedwait(msg_ring_sem_t* sem, int timeout_ms) {
    TickType_t ticks;
    
    if (timeout_ms < 0) {
        /* Wait indefinitely */
        BaseType_t result = xSemaphoreTake(*sem, portMAX_DELAY);
        return (result == pdTRUE) ? 0 : -1;
    } else if (timeout_ms == 0) {
        /* Non-blocking */
        BaseType_t result = xSemaphoreTake(*sem, 0);
        return (result == pdTRUE) ? 0 : -1;
    } else {
        /* Timed wait */
        ticks = pdMS_TO_TICKS(timeout_ms);
        if (ticks == 0) {
            ticks = 1; /* Ensure at least one tick */
        }
        BaseType_t result = xSemaphoreTake(*sem, ticks);
        return (result == pdTRUE) ? 0 : -1;
    }
}

/**
 * @brief Post (increment) a semaphore
 * 
 * @param sem Pointer to the semaphore to post
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_sem_post(msg_ring_sem_t* sem) {
    BaseType_t result = xSemaphoreGive(*sem);
    return (result == pdTRUE) ? 0 : -1;
}

/**
 * @brief Destroy a semaphore
 * 
 * @param sem Pointer to the semaphore to destroy
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_sem_destroy(msg_ring_sem_t* sem) {
    if (*sem != NULL) {
        vSemaphoreDelete(*sem);
        *sem = NULL;
    }
    return 0;
}

/**
 * @brief Get timeout target time based on current time and timeout duration
 * 
 * @param timeout_target Pointer to TickType_t structure to store timeout target time
 * @param timeout_ms Timeout duration in milliseconds
 */
static inline void msg_ring_get_timeout_target(TickType_t* timeout_target, int timeout_ms) {
    TickType_t current_ticks = xTaskGetTickCount();
    if (timeout_ms > 0) {
        TickType_t timeout_ticks = pdMS_TO_TICKS(timeout_ms);
        if (timeout_ticks == 0) {
            timeout_ticks = 1; /* Ensure at least one tick */
        }
        *timeout_target = current_ticks + timeout_ticks;
    } else {
        *timeout_target = current_ticks;
    }
}

/**
 * @brief Check if timeout has occurred
 * 
 * @param timeout_target Pointer to the target timeout time
 * @return int 1 if timeout occurred, 0 otherwise
 */
static inline int msg_ring_is_timeout(TickType_t* timeout_target) {
    TickType_t current_ticks = xTaskGetTickCount();
    return (current_ticks >= *timeout_target) ? 1 : 0;
}

#endif  /* MESSAGE_RING_PORTING_H */
