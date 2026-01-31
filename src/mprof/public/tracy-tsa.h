#pragma once

// c++ headers ------------------------------------------

// public project headers -------------------------------
#include "mbase/public/tsa.h"
#include "mprof/public/tracy.h"

#if !defined(MBASE_FORCE_INLINE)
# if defined(__GNUC__)
#   define MBASE_FORCE_INLINE __attribute__((always_inline)) inline
# elif defined(_MSC_VER)
#   define MBASE_FORCE_INLINE __forceinline
# else
#   define MBASE_FORCE_INLINE inline
# endif
#endif

#if MPROF_ENABLE_TRACY && MPROF_INTERNAL_TRACY_ENABLE

namespace mprof {

template<class T>
class MBASE_CAPABILITY("mutex") TsaTracyLockable {
public:
  MBASE_FORCE_INLINE explicit TsaTracyLockable(tracy::SourceLocationData const* srcloc) :
    m_ctx(srcloc)
  {
  }
  MBASE_DISALLOW_COPY(TsaTracyLockable);

  MBASE_FORCE_INLINE void lock() MBASE_ACQUIRE() {
    const auto runAfter = m_ctx.BeforeLock();
    m_lockable.lock();
    if (runAfter) {
      m_ctx.AfterLock();
    }
  }
  MBASE_FORCE_INLINE void unlock() MBASE_RELEASE() {
    m_lockable.unlock();
    m_ctx.AfterUnlock();
  }
  MBASE_FORCE_INLINE bool try_lock() MBASE_TRY_ACQUIRE(true) {
    const auto acquired = m_lockable.try_lock();
    m_ctx.AfterTryLock(acquired);
    return acquired;
  }

  MBASE_FORCE_INLINE void Mark(tracy::SourceLocationData const* srcloc) {
    m_ctx.Mark(srcloc);
  }
  MBASE_FORCE_INLINE void CustomName(char const* name, size_t size) {
    m_ctx.CustomName(name, size);
  }

private:
  T m_lockable;
  tracy::LockableCtx m_ctx;
};

template<class T>
class MBASE_CAPABILITY("mutex") TsaTracySharedLockable {
public:
  MBASE_FORCE_INLINE explicit TsaTracySharedLockable(tracy::SourceLocationData const* srcloc) :
    m_ctx(srcloc)
  {
  }
  MBASE_DISALLOW_COPY(TsaTracySharedLockable);

  MBASE_FORCE_INLINE void lock() MBASE_ACQUIRE() {
    const auto runAfter = m_ctx.BeforeLock();
    m_lockable.lock();
    if (runAfter) {
      m_ctx.AfterLock();
    }
  }
  MBASE_FORCE_INLINE void unlock() MBASE_RELEASE() {
    m_lockable.unlock();
    m_ctx.AfterUnlock();
  }
  MBASE_FORCE_INLINE bool try_lock() MBASE_TRY_ACQUIRE(true) {
    const auto acquired = m_lockable.try_lock();
    m_ctx.AfterTryLock(acquired);
    return acquired;
  }

  MBASE_FORCE_INLINE void lock_shared() MBASE_ACQUIRE_SHARED() {
    const auto runAfter = m_ctx.BeforeLockShared();
    m_lockable.lock_shared();
    if (runAfter) {
      m_ctx.AfterLockShared();
    }
  }
  MBASE_FORCE_INLINE void unlock_shared() MBASE_RELEASE_SHARED() {
    m_lockable.unlock_shared();
    m_ctx.AfterUnlockShared();
  }
  MBASE_FORCE_INLINE bool try_lock_shared() MBASE_TRY_ACQUIRE_SHARED(true) {
    const auto acquired = m_lockable.try_lock_shared();
    m_ctx.AfterTryLockShared(acquired);
    return acquired;
  }

  MBASE_FORCE_INLINE void Mark(tracy::SourceLocationData const* srcloc) {
    m_ctx.Mark(srcloc);
  }
  MBASE_FORCE_INLINE void CustomName(char const* name, size_t size) {
    m_ctx.CustomName(name, size);
  }

private:
  T m_lockable;
  tracy::SharedLockableCtx m_ctx;
};

} // namespace mprof

# define MPROF_TracyTsaLockable(type, varname) mprof::TsaTracyLockable<type> varname { [] () -> const tracy::SourceLocationData* { static constexpr tracy::SourceLocationData srcloc { nullptr, #type " " #varname, TracyFile, TracyLine, 0 }; return &srcloc; }() }
# define MPROF_TracyTsaLockableN(type, varname, desc) mprof::TsaTracyLockable<type> varname { [] () -> const tracy::SourceLocationData* { static constexpr tracy::SourceLocationData srcloc { nullptr, desc, TracyFile, TracyLine, 0 }; return &srcloc; }() }
# define MPROF_TracyTsaSharedLockable(type, varname) mprof::TsaTracySharedLockable<type> varname { [] () -> const tracy::SourceLocationData* { static constexpr tracy::SourceLocationData srcloc { nullptr, #type " " #varname, TracyFile, TracyLine, 0 }; return &srcloc; }() }
# define MPROF_TracyTsaSharedLockableN(type, varname, desc) mprof::TsaTracySharedLockable<type> varname { [] () -> const tracy::SourceLocationData* { static constexpr tracy::SourceLocationData srcloc { nullptr, desc, TracyFile, TracyLine, 0 }; return &srcloc; }() }

# define MPROF_TracyTsaLockableMutable(type, varname) mprof::TsaTracyLockable<type> mutable varname { [] () -> const tracy::SourceLocationData* { static constexpr tracy::SourceLocationData srcloc { nullptr, #type " " #varname, TracyFile, TracyLine, 0 }; return &srcloc; }() }
# define MPROF_TracyTsaSharedLockableMutable(type, varname) mprof::TsaTracySharedLockable<type> mutable varname { [] () -> const tracy::SourceLocationData* { static constexpr tracy::SourceLocationData srcloc { nullptr, #type " " #varname, TracyFile, TracyLine, 0 }; return &srcloc; }() }

#else

namespace mprof {

template<class T>
class MBASE_CAPABILITY("mutex") TsaTracyLockable {
public:
  TsaTracyLockable() = default;
  ~TsaTracyLockable() = default;
  MBASE_DISALLOW_COPY(TsaTracyLockable);

  MBASE_FORCE_INLINE void lock() MBASE_ACQUIRE() {
    m_lockable.lock();
  }
  MBASE_FORCE_INLINE void unlock() MBASE_RELEASE() {
    m_lockable.unlock();
  }
  MBASE_FORCE_INLINE bool try_lock() MBASE_ACQUIRE() {
    return m_lockable.try_lock();
  }

private:
  T m_lockable;
};

template<class T>
class MBASE_CAPABILITY("mutex") TsaTracySharedLockable {
public:
  TsaTracySharedLockable() = default;
  ~TsaTracySharedLockable() = default;
  MBASE_DISALLOW_COPY(TsaTracySharedLockable);

  MBASE_FORCE_INLINE void lock() MBASE_ACQUIRE() {
    m_lockable.lock();
  }
  MBASE_FORCE_INLINE void unlock() MBASE_RELEASE() {
    m_lockable.unlock();
  }
  MBASE_FORCE_INLINE bool try_lock() MBASE_TRY_ACQUIRE(true) {
    return m_lockable.try_lock();
  }

  MBASE_FORCE_INLINE void lock_shared() MBASE_ACQUIRE_SHARED() {
    m_lockable.lock_shared();
  }
  MBASE_FORCE_INLINE void unlock_shared() MBASE_RELEASE_SHARED() {
    m_lockable.unlock_shared();
  }
  MBASE_FORCE_INLINE bool try_lock_shared() MBASE_TRY_ACQUIRE_SHARED(true) {
    return m_lockable.try_lock_shared();
  }

private:
  T m_lockable;
};

} // namespace mprof

# define MPROF_TracyTsaLockable(type, varname) mprof::TsaTracyLockable<type> varname
# define MPROF_TracyTsaLockableN(type, varname, desc) mprof::TsaTracyLockable<type> varname
# define MPROF_TracyTsaSharedLockable(type, varname) mprof::TsaTracySharedLockable<type> varname
# define MPROF_TracyTsaSharedLockableN(type, varname, desc) mprof::TsaTracySharedLockable<type> varname

# define MPROF_TracyTsaLockableMutable(type, varname) mprof::TsaTracyLockable<type> mutable varname
# define MPROF_TracyTsaSharedLockableMutable(type, varname) mprof::TsaTracySharedLockable<type> mutable varname

#endif
