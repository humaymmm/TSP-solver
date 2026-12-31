#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#else
#define EMSCRIPTEN_KEEPALIVE
#endif

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <random>
#include <cstdint>
#include <bit>
using namespace std;

int pts_flat[1000];
int tour_out[500];
double total_dist = 0.0;
extern "C" {
  EMSCRIPTEN_KEEPALIVE void solve() {
    vector<vector<int>> a(500,vector<int>(2));
    vector<int> used;
    vector<int> t{1, 1, -1, -1, 0, 0, 1, -1};
    vector<int> t2{1, -1, 1, -1, 1, -1, 0, 0};
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(1,100);
    for (int i = 0; i < 500; i++) {
        for (int j = 0; j < 2; j++) {
            a[i][j] = dist(gen);
        }
    }
    auto distance = [&](int c1, int c2) {
    float dx = a[c1][0] - a[c2][0];
    float dy = a[c1][1] - a[c2][1];
    return sqrt(dx * dx + dy * dy);
    };
    int b = 0;
    int ef = 0;
    double dis, dx, dy;
    vector<float>opt2(2);
    vector<float>opt3(4);
    vector<uint8_t>visited(500, 0);
    float shor = 16384;
    int id;
    int x1, x2, y1, y2;
    used.push_back(0);
    visited[0] = 1;
    double total = 0.0;
    while (used.size() < 500){
        for (int i = 0; i < 500; i++) {
            if (i != b) {
                x1 = a[b][0];
                x2 = a[i][0];
                y1 = a[b][1];
                y2 = a[i][1];
                dis = sqrt((x2 - x1)*(x2 - x1) + (y2 - y1)*(y2 - y1));
            }
            if (visited[i] == 1) continue;
            if (dis < shor) {
                shor = dis;
                id = i;
        }
        }
        b = id;
        visited[b] = 1;
        used.push_back(b);
        shor = 16384;
        }
    bool improved = true;
    vector<int>::iterator it1, it2, it3;
    int u1, u2, v1, v2, w1, w2, dx1, dx2, dx3, dy1, dy2, dy3;
    int cnt = 0;
    float dis1, dis2, dis3;
    vector<int> nearest(12500, 0);
    vector<float> dise(500, 100000);
    vector<float> diz;
    for (int i = 0; i < 500; i++) {
        for (int j = 0; j < 500; j++) {
            if (i == j) continue;
            dise[j] = distance(i, j);
        }
        diz = dise;
        partial_sort(diz.begin(), diz.begin() + 25, diz.end());
        dis = diz[24];
        for (int j = 0; j < 500; j++) {
            if (dise[j] <= diz[24]) {
                nearest[25*i + cnt] = j;
                cnt++;
                if (cnt == 25) break;
            }
        }
        fill(dise.begin(), dise.end(), 100000);
        cnt = 0;
    }
    while (improved) {
        improved = false;
        for (int i = 0; i < 497; i++) {
            for (int k = i + 2; k < 499; k++) {
                for (int j = 0; j < 4; j++) {
                    if (j == 0) {
                        opt2[0] = distance(used[i], used[k]);
                    }
                    else if (j == 1) {
                        opt2[0] = distance(used[i + 1], used[k + 1]) + opt2[0];
                    }
                    else if (j == 2) {         
                        opt2[1] = distance(used[i], used[i + 1]);
                        
                    }
                    else {
                        opt2[1] = distance(used[k], used[k + 1]) + opt2[1];
                    }
                }
                if (opt2[0] - opt2[1] + 1e-09 < 0) {
                    reverse(used.begin() + i + 1, used.begin() + k + 1);
                    improved = true;
                }
            }
        }
        if (improved == false) {
            for (int i = 0; i < 497; i++) {
                u1 = used[i];
                u2 = used[i + 1];
                for (int j = i + 1; j < 498; j++) {
                    v1 = used[j];
                    v2 = used[j + 1];
                    for (int i1 = 0; i1 < 50; i1++) {
                        if (i1 < 25 && nearest[25*u1 + i1] == v2) {
                            ef = 0;
                            break;
                        }
                        else if (i1 >= 25 && nearest[25*u1 + i1 - 25] == v1) {
                            ef = 0;
                            break;
                        }
                        else if (i1 == 49 && !(nearest[25*u1+i1-25] == v1)) {                                ef = 1;
                            ef = 1;
                        }
                    }
                        if (ef == 1) {
                            ef = 0;
                            continue;
                    }
                    for (int k = j + 1; k < 499; k++) {
                        w1 = used[k];
                        w2 = used[k + 1];
                        for (int i1 = 0; i1 < 50; i1++) {
                            if (i1 < 25 && nearest[25*u1 + i1] == v2) {
                                ef = 0;
                                break;
                            }
                            else if (i1 >= 25 && nearest[25*u1 + i1 - 25] == w1) {
                                ef = 0;
                                break;
                            }
                            else if (i1 == 49 && !(nearest[25*u1+i1-25] == w1)) {
                                ef = 1;
                            }
                        }
                        if (ef == 1) {
                            ef = 0;
                            continue;
                        }
                        it1 = used.begin() + i + 1;
                        it2 = used.begin() + j + 1;
                        it3 = used.begin() + k + 1;
                        dis1 = distance(u2, u1);
                        dis2 = distance(v2, v1);
                        dis3 = distance(w2, w1);
                        dis = dis1 + dis2 + dis3;
                        if (distance(u1, v2) > dis && distance(u1, w1) > dis) {
                            continue;
                        }
                        for (int p = 0; p < 4; p++) {
                            if (p == 0) {
                                dis1 = distance(v2, u1);
                                dis2 = distance(u2, w1);
                                dis3 = distance(w2, v1);
                            }
                            else if (p ==1) {
                                dis1 = distance(u1, v2);
                                dis2 = distance(w1, v1);
                                dis3 = distance(u2, w2);
                            }
                            else if (p == 2) {
                                dis1 = distance(u1, w1);
                                dis2 = distance(v2, u2);
                                dis3 = distance(v1, w2);
                            }
                            else {
                                dis1 = distance(u1, v1);
                                dis2 = distance(u2, w1);
                                dis3 = distance(v2, w2);
                            }
                            opt3[p] = dis1 + dis2 + dis3;
                            if (opt3[p] + 1e-09 < dis) {
                                improved = true;
                                if (p == 0) {
                                    rotate(it1, it2, it3);
                                }
                                else if (p == 1) {
                                    reverse(it1, it2);
                                    rotate(it1, it2, it3);
                                }
                                else if (p == 2) {
                                    reverse(it2, it3);
                                    rotate(it1, it2, it3);
                                }
                                else {
                                    reverse(it1, it2);
                                    reverse(it2, it3);
                                }
                                break;
                            }
                        }
                        if (improved == true) {
                            break;
                        }
                    }
                    if (improved == true) {
                        break;
                    }
                }
                if (improved == true) {
                    break;
                }
            }
        }
    }
    for (int i = 0; i < 499; i++) {
        x1 = a[used[i]][0];
        x2 = a[used[i + 1]][0];
        y1 = a[used[i]][1];
        y2 = a[used[i + 1]][1];
        dx = x2 - x1;
        dy = y2 - y1;
        total += sqrt(dx*dx + dy*dy);
    }
    total_dist = total;
    for (int i = 0; i < 500; i++) {
        pts_flat[i * 2] = a[i][0];
        pts_flat[i * 2 + 1] = a[i][1];
        tour_out[i] = used[i];
    }
  }

  EMSCRIPTEN_KEEPALIVE int* get_pts() { return pts_flat; }
  EMSCRIPTEN_KEEPALIVE int* get_used() { return tour_out; }
  EMSCRIPTEN_KEEPALIVE double get_total() { return total_dist; }
}

#ifndef __EMSCRIPTEN__
int main() {
  solve();
  cout << "Total Distance: " << total_dist << "\n";
  return 0;
}
#endif
