#include "worker.h"
#include "config.h"
#include "shared_state.h"
#include <iostream>
#include <syncstream>
#include <thread>
#include <chrono>

void f(char id, int index) {

    std::osyncstream(std::cout) << "Action " << index << " of set " << id << " completed.\n";
}

bool try_execute(char id, std::atomic<int>& idx, std::atomic<int>& done_cnt, int max_cnt, std::latch& signal) {
    int i = idx.load(std::memory_order_relaxed);
    if (i > max_cnt) return false;

    if (idx.compare_exchange_strong(i, i + 1)) {
        f(id, i);

        int completed = ++done_cnt;

        if (completed == max_cnt) {
            signal.count_down();
        }
        return true;
    }
    return false;
}

void worker_routine() {
    while (true) {
        bool work_done = false;


        if (try_execute('a', idx_a, done_cnt_a, CNT_A, signal_a)) { work_done = true; continue; }
        if (try_execute('b', idx_b, done_cnt_b, CNT_B, signal_b)) { work_done = true; continue; }


        bool a_done = signal_a.try_wait();
        bool b_done = signal_b.try_wait();


        if (a_done) {

            if (try_execute('c', idx_c, done_cnt_c, CNT_C, signal_c)) { work_done = true; continue; }
            if (try_execute('d', idx_d, done_cnt_d, CNT_D, signal_d)) { work_done = true; continue; }
        }
        if (b_done) {

            if (try_execute('e', idx_e, done_cnt_e, CNT_E, signal_e)) { work_done = true; continue; }
            if (try_execute('f', idx_f, done_cnt_f, CNT_F, signal_f)) { work_done = true; continue; }
        }

        bool c_done = signal_c.try_wait();
        bool d_done = signal_d.try_wait();
        bool e_done = signal_e.try_wait();
        bool f_done = signal_f.try_wait();


        if (c_done) {

            if (try_execute('g', idx_g, done_cnt_g, CNT_G, signal_g)) { work_done = true; continue; }
        }


        if (d_done && e_done) {
            if (try_execute('h', idx_h, done_cnt_h, CNT_H, signal_h)) { work_done = true; continue; }
        }

        if (f_done) {

            if (try_execute('i', idx_i, done_cnt_i, CNT_I, signal_i)) { work_done = true; continue; }
        }

        bool g_done = signal_g.try_wait();
        bool h_done = signal_h.try_wait();
        bool i_done = signal_i.try_wait();


        if (g_done && h_done && i_done) {
            if (try_execute('j', idx_j, done_cnt_j, CNT_J, signal_j)) { work_done = true; continue; }
        }


        if (signal_j.try_wait()) {
            break;
        }


        if (!work_done) {
            std::this_thread::yield();
        }
    }
}