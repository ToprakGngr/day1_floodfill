#include <cassert>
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

int main(){
    test_single_tile();
    test_50x50();
    return 0;
}