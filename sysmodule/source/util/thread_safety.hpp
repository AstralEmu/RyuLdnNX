/**
 * @file thread_safety.hpp
 * @brief Clang thread-safety annotations and an annotated scoped lock.
 *
 * The macros expand to nothing outside clang, so the device build (GCC) is
 * unaffected. libstdc++'s std::scoped_lock carries no annotations, hence
 * RYU_GUARDED_BY members can only be checked through ScopedLock below.
 */
#ifndef SYSMODULE_SOURCE_UTIL_THREAD_SAFETY_HPP_
#define SYSMODULE_SOURCE_UTIL_THREAD_SAFETY_HPP_

#ifdef __clang__
/** @brief Clang capability attribute applied to a function declaration. */
#define RYU_TSA(x) __attribute__((x))
#else
/** @brief Clang capability attribute; expands to nothing outside clang. */
#define RYU_TSA(x)
#endif

#ifdef __clang__
/** @brief Clang class attribute applied to a type definition. */
#define RYU_CLASS_TSA(x) [[clang::x]]
/** @brief Marks a member guarded by the given mutex. */
#define RYU_GUARDED_BY(m) __attribute__((guarded_by(m)))
/** @brief Marks a method that requires the given capability. */
#define RYU_REQUIRES(m) __attribute__((requires_capability(m)))
#else
/** @brief Clang class attribute; expands to nothing outside clang. */
#define RYU_CLASS_TSA(x)
/** @brief Mutex-guard annotation; expands to nothing outside clang. */
#define RYU_GUARDED_BY(m)
/** @brief Capability requirement; expands to nothing outside clang. */
#define RYU_REQUIRES(m)
#endif

namespace ryu {

/// RAII lock over any Lockable, visible to -Wthread-safety.
template <class M>
class RYU_CLASS_TSA(scoped_lockable) ScopedLock {
public:
    /**
     * @brief Locks the mutex for the lifetime of this guard.
     *
     * @param mutex The Lockable to acquire.
     */
    explicit ScopedLock(M& mutex) RYU_TSA(acquire_capability(mutex))
        : m_mutex(mutex) {
        m_mutex.lock();
    }
    ~ScopedLock() RYU_TSA(release_capability()) {
        m_mutex.unlock();
    }
    ScopedLock(const ScopedLock&) = delete;
    ScopedLock& operator=(const ScopedLock&) = delete;

private:
    /** @brief The mutex held for the lifetime of this guard. */
    M& m_mutex;
};

}  // namespace ryu
#endif  // SYSMODULE_SOURCE_UTIL_THREAD_SAFETY_HPP_
