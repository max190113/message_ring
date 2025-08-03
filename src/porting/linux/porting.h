#ifndef MESSAGE_RING_PORTING_H
#define MESSAGE_RING_PORTING_H

#include <stdint.h>
#include <semaphore.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

/**
 * @brief Mutex type encapsulation
 */
typedef pthread_mutex_t msg_ring_mutex_t;

/**
 * @brief Semaphore type encapsulation
 */
typedef sem_t msg_ring_sem_t;

/**
 * @brief Memory allocation function encapsulation
 */
#define msg_ring_malloc malloc

/**
 * @brief Memory deallocation function encapsulation
 */
#define msg_ring_free free

/**
 * @brief Initialize a mutex
 * 
 * @param mutex Pointer to the mutex to initialize
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_mutex_init(msg_ring_mutex_t* mutex) {
    return pthread_mutex_init(mutex, NULL);
}

/**
 * @brief Lock a mutex
 * 
 * @param mutex Pointer to the mutex to lock
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_mutex_lock(msg_ring_mutex_t* mutex) {
    return pthread_mutex_lock(mutex);
}

/**
 * @brief Unlock a mutex
 * 
 * @param mutex Pointer to the mutex to unlock
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_mutex_unlock(msg_ring_mutex_t* mutex) {
    return pthread_mutex_unlock(mutex);
}

/**
 * @brief Destroy a mutex
 * 
 * @param mutex Pointer to the mutex to destroy
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_mutex_destroy(msg_ring_mutex_t* mutex) {
    return pthread_mutex_destroy(mutex);
}

/**
 * @brief Initialize a semaphore
 * 
 * @param sem Pointer to the semaphore to initialize
 * @param value Initial value of the semaphore
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_sem_init(msg_ring_sem_t* sem, unsigned int value) {
    return sem_init(sem, 0, value);
}

/**
 * @brief Wait on a semaphore (blocking)
 * 
 * @param sem Pointer to the semaphore to wait on
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_sem_wait(msg_ring_sem_t* sem) {
    return sem_wait(sem);
}

/**
 * @brief Try to wait on a semaphore (non-blocking)
 * 
 * @param sem Pointer to the semaphore to try waiting on
 * @return int 0 on success, error code on failure (e.g., EAGAIN if semaphore is not available)
 */
static inline int msg_ring_sem_trywait(msg_ring_sem_t* sem) {
    return sem_trywait(sem);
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
    if (timeout_ms < 0) {
        /* Wait indefinitely */
        return sem_wait(sem);
    } else if (timeout_ms == 0) {
        /* Non-blocking */
        return sem_trywait(sem);
    } else {
        /* Timed wait */
        struct timespec ts;
        clock_gettime(CLOCK_REALTIME, &ts);
        ts.tv_sec += timeout_ms / 1000;
        ts.tv_nsec += (timeout_ms % 1000) * 1000000;
        if (ts.tv_nsec >= 1000000000) {
            ts.tv_sec++;
            ts.tv_nsec -= 1000000000;
        }
        return sem_timedwait(sem, &ts);
    }
}

/**
 * @brief Post (increment) a semaphore
 * 
 * @param sem Pointer to the semaphore to post
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_sem_post(msg_ring_sem_t* sem) {
    return sem_post(sem);
}

/**
 * @brief Destroy a semaphore
 * 
 * @param sem Pointer to the semaphore to destroy
 * @return int 0 on success, error code on failure
 */
static inline int msg_ring_sem_destroy(msg_ring_sem_t* sem) {
    return sem_destroy(sem);
}

/**
 * @brief Get timeout target time based on current time and timeout duration
 * 
 * @param timeout_target Pointer to timespec structure to store timeout target time
 * @param timeout_ms Timeout duration in milliseconds
 */
static inline void msg_ring_get_timeout_target(struct timespec* timeout_target, int timeout_ms) {
    clock_gettime(CLOCK_REALTIME, timeout_target);
    if (timeout_ms > 0) {
        timeout_target->tv_sec += timeout_ms / 1000;
        timeout_target->tv_nsec += (timeout_ms % 1000) * 1000000;
        if (timeout_target->tv_nsec >= 1000000000) {
            timeout_target->tv_sec++;
            timeout_target->tv_nsec -= 1000000000;
        }
    }
}

/**
 * @brief Check if timeout has occurred
 * 
 * @param timeout_target Pointer to the target timeout time
 * @return int 1 if timeout occurred, 0 otherwise
 */
static inline int msg_ring_is_timeout(struct timespec* timeout_target) {
    struct timespec current_time;
    clock_gettime(CLOCK_REALTIME, &current_time);
    
    /* Check if current time has exceeded timeout target */
    if (current_time.tv_sec > timeout_target->tv_sec) {
        return 1;
    } else if (current_time.tv_sec == timeout_target->tv_sec && 
               current_time.tv_nsec >= timeout_target->tv_nsec) {
        return 1;
    }
    return 0;
}

#endif  /* MESSAGE_RING_PORTING_H */
