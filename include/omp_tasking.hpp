#ifndef OMP_TASKING_HPP
#define OMP_TASKING_HPP

#include <cstddef>
#include <utility>
#include <omp.h>

namespace omptask {

template <typename F>
inline void doinparallel(std::size_t num_threads, F&& fn) {
    #pragma omp parallel num_threads(static_cast<int>(num_threads))
    {
        #pragma omp single nowait
        {
            fn();
        }
    }
}

template <typename F>
inline void taskstart(F&& fn) {
    auto func = std::forward<F>(fn);
    #pragma omp task firstprivate(func)
    {
        func();
    }
}

inline void taskwait() {
    #pragma omp taskwait
}

} // namespace omptask

#endif
