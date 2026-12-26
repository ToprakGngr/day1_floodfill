#include <cassert>
#include <chrono>
#include <climits>
#include <cstdint>
#include <iostream>
#include <vector>
#include <queue>
#include <array>

constexpr std::array<std::pair<int, int>, 4> adj{{{1, 0}, {0, 1}, {-1, 0}, {0, -1}}};

enum class Surface : uint8_t{
    EMPTY,
    FIRE,
    WATER, 
    OIL,
    STEAM
};

bool in_bounds(int width, int height, int x, int y){
    if(x < 0 || x >= width || y < 0 || y >= height) return false;
    return true;
}

int to_index(int width, int height, int x, int y){
    if(in_bounds(width, height, x, y)) return y*width + x;
    return -1;
}

char surface_to_char(Surface c){
    switch (c) {
        case Surface::FIRE: return 'F';
        case Surface::OIL: return 'O';
        case Surface::WATER: return 'W';
        case Surface::STEAM: return 'S';
        case Surface::EMPTY: return '.';
    }
    return '?';
}

void print_grid(const std::vector<Surface> &grid, int width, int height){
    for(int i = 0; i < height; i++){
        for(int j = 0; j < width; j++){
            std::cout << surface_to_char(grid[to_index(width, height, j, i)]) << ' ';
        }
        std::cout << '\n';
    }
    std::cout << '\n';
}

int ignite(std::vector<Surface> &grid, int x, int y, int width, int height){
    int total_fire = 0;

    if(!in_bounds(width, height, x, y)) return 0;
    int curr = to_index(width, height, x, y);
    Surface curr_surf = grid[curr];

    if(curr_surf != Surface::OIL) return 0;

    std::queue<std::pair<int, int>> surfaces;
    surfaces.emplace(x, y);
    total_fire++;
    grid[curr] = Surface::FIRE;

    while(!surfaces.empty()){
        int cord_x = surfaces.front().first;
        int cord_y = surfaces.front().second;
        surfaces.pop();

        for(auto& nei : adj){
            int nei_x = cord_x + nei.first;
            int nei_y = cord_y + nei.second;

            if(!in_bounds(width, height, nei_x, nei_y)) continue;
            int actual_ind = to_index(width, height, nei_x, nei_y);
            if(grid[actual_ind] == Surface::OIL){
                grid[actual_ind] = Surface::FIRE;
                total_fire++;
                surfaces.emplace(nei_x, nei_y);
            }
            else if(grid[actual_ind] == Surface::WATER){
                grid[actual_ind] = Surface::STEAM;
            }
        }
    }
    return total_fire;
}

void test_single_tile() {
    int w = 5;
    int h = 5;
    std::vector<Surface> grid(w * h, Surface::EMPTY);
    grid[to_index(w, h, 2, 2)] = Surface::OIL;

    print_grid(grid, w, h);
    int ignited = ignite(grid, 2, 2, w, h);
    print_grid(grid, w, h);
    assert(ignited == 1);
    assert(grid[to_index(w, h, 2, 2)] == Surface::FIRE);
    assert(grid[to_index(w, h, 0, 0)] == Surface::EMPTY);
}

void test_50x50() {
    int w = 50;
    int h = 50;
    std::vector<Surface> grid(w * h, Surface::OIL);

    print_grid(grid, w, h);

    int ignited = ignite(grid, 0, 0, w, h);
    assert(ignited == 2500);
    for (Surface tile : grid) {
        assert(tile == Surface::FIRE);
    }
    print_grid(grid, w, h);
}
void test_extreme_bounds() {
    std::vector<Surface> empty_grid;
    assert(ignite(empty_grid, 0, 0, 0, 0) == 0);
    assert(ignite(empty_grid, 0, 0, 0, 5) == 0);

    int w = 5, h = 4;
    std::vector<Surface> grid(w * h, Surface::OIL);
    assert(ignite(grid, -1, 0, w, h) == 0);
    assert(ignite(grid, 0, -1, w, h) == 0);
    assert(ignite(grid, w, 0, w, h) == 0);
    assert(ignite(grid, 0, h, w, h) == 0);
    assert(ignite(grid, INT_MAX, INT_MIN, w, h) == 0);
    std::cout << "[PASS] extreme_bounds\n";
}

void test_thin_strips() {
    // Visual sanity check on a small 8x1 strip
    std::vector<Surface> small_row(8, Surface::OIL);
    std::cout << "Thin strip (8x1) before:\n";
    print_grid(small_row, 8, 1);
    assert(ignite(small_row, 7, 0, 8, 1) == 8);
    std::cout << "Thin strip (8x1) after:\n";
    print_grid(small_row, 8, 1);

    // Big strips (no print)
    std::vector<Surface> row(1000, Surface::OIL);
    assert(ignite(row, 999, 0, 1000, 1) == 1000);

    std::vector<Surface> col(1000, Surface::OIL);
    assert(ignite(col, 0, 999, 1, 1000) == 1000);
    std::cout << "[PASS] thin_strips\n";
}

void test_checkerboard_no_diagonal_leak() {
    // Small 6x6 checkerboard so you can visually verify F, S, O, W
    int sw = 6, sh = 6;
    std::vector<Surface> small(sw * sh, Surface::EMPTY);
    for (int y = 0; y < sh; ++y) {
        for (int x = 0; x < sw; ++x) {
            small[to_index(sw, sh, x, y)] = ((x + y) % 2 == 0) ? Surface::OIL : Surface::WATER;
        }
    }
    std::cout << "Checkerboard (6x6) before:\n";
    print_grid(small, sw, sh);
    assert(ignite(small, 0, 0, sw, sh) == 1);
    std::cout << "Checkerboard (6x6) after:\n";
    print_grid(small, sw, sh);

    // Full 100x100 stress check (no print)
    int w = 100, h = 100;
    std::vector<Surface> grid(w * h, Surface::EMPTY);
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            grid[to_index(w, h, x, y)] = ((x + y) % 2 == 0) ? Surface::OIL : Surface::WATER;
        }
    }
    assert(ignite(grid, 0, 0, w, h) == 1);
    assert(grid[to_index(w, h, 0, 0)] == Surface::FIRE);
    assert(grid[to_index(w, h, 1, 0)] == Surface::STEAM);
    assert(grid[to_index(w, h, 0, 1)] == Surface::STEAM);
    assert(grid[to_index(w, h, 1, 1)] == Surface::OIL);
    assert(grid[to_index(w, h, 2, 1)] == Surface::WATER);
    std::cout << "[PASS] checkerboard\n";
}

void test_one_million_tiles_perf() {
    int w = 1000, h = 1000;
    std::vector<Surface> grid(w * h, Surface::OIL);

    auto start = std::chrono::steady_clock::now();
    int ignited = ignite(grid, 500, 500, w, h);
    auto end = std::chrono::steady_clock::now();

    assert(ignited == 1'000'000);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
    std::cout << "[PASS] 1M tile flood-fill took: " << ms << " ms\n";
}
int main(){
    test_single_tile();
    test_50x50();
    test_extreme_bounds();
    test_thin_strips();
    test_checkerboard_no_diagonal_leak();
    test_one_million_tiles_perf();

    return 0;
}