/*
 *   libpal - Automated Placement of Labels Library     http://pal.heig-vd.ch
 *
 *
 *   Copyright (C) 2007, 2008 MIS-TIC, HEIG-VD (University of Applied Sciences Western Switzerland)
 *   Copyright (C) 2008, 2009 IICT-SYSIN, HEIG-VD (University of Applied Sciences Western Switzerland)
 *
 *
 * This file is part of libpal.
 *
 * libpal is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * libpal is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with libpal. If not, see <http://www.gnu.org/licenses/>.
 *
 */
#ifndef _SIMPLE_MUTEX_H_
#define _SIMPLE_MUTEX_H_

#ifdef _WIN32
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #include <windows.h>
#else
    #include <pthread.h>
#endif

namespace pal {

#ifdef _WIN32
    class SimpleMutex {
    private:
        CRITICAL_SECTION cs_;

    public:
        SimpleMutex() {
            InitializeCriticalSection(&cs_);
        }

        ~SimpleMutex() {
            DeleteCriticalSection(&cs_);
        }

        void lock() {
            EnterCriticalSection(&cs_);
        }

        void unlock() {
            LeaveCriticalSection(&cs_);
        }

        // Non-copyable and non-movable
        SimpleMutex(const SimpleCU&) = delete;
        SimpleMutex& operator=(const SimpleMutex&) = delete;
    };

#else // POSIX / pthread
    class SimpleMutex {
    private:
        pthread_mutex_t mutex_ = PTHREAD_MUTEX_INITIALIZER;

    public:
        SimpleMutex() {
            // If not using static initializer, you'd call pthread_mutex_init
            // But PTHREAD_MUTEX_INITIALIZER is sufficient for default mutex
        }

        ~SimpleMutex() {
            pthread_mutex_destroy(&mutex_);
        }

        void lock() {
            pthread_mutex_lock(&mutex_);
        }

        void unlock() {
            pthread_mutex_unlock(&mutex_);
        }

        SimpleMutex(const SimpleMutex&) = delete;
        SimpleMutex& operator=(const SimpleMutex&) = delete;
    };

#endif // _WIN32

} // namespace pal

#endif // _SIMPLE_MUTEX_H_
