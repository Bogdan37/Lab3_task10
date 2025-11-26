#pragma once
#include <atomic>
#include <latch>


extern std::atomic<int> idx_a, idx_b, idx_c, idx_d, idx_e,
        idx_f, idx_g, idx_h, idx_i, idx_j;


extern std::atomic<int> done_cnt_a, done_cnt_b, done_cnt_c, done_cnt_d, done_cnt_e,
        done_cnt_f, done_cnt_g, done_cnt_h, done_cnt_i, done_cnt_j;


extern std::latch signal_a, signal_b, signal_c, signal_d, signal_e,
        signal_f, signal_g, signal_h, signal_i, signal_j;
