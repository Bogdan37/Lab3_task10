#include "shared_state.h"


std::atomic<int> idx_a{1}, idx_b{1}, idx_c{1}, idx_d{1}, idx_e{1},
        idx_f{1}, idx_g{1}, idx_h{1}, idx_i{1}, idx_j{1};


std::atomic<int> done_cnt_a{0}, done_cnt_b{0}, done_cnt_c{0}, done_cnt_d{0}, done_cnt_e{0},
        done_cnt_f{0}, done_cnt_g{0}, done_cnt_h{0}, done_cnt_i{0}, done_cnt_j{0};


std::latch signal_a{1}, signal_b{1}, signal_c{1}, signal_d{1}, signal_e{1},
        signal_f{1}, signal_g{1}, signal_h{1}, signal_i{1}, signal_j{1};
