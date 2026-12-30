#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <random>
using namespace std;
int main() 
{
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
    double dx = a[c1][0] - a[c2][0];
    double dy = a[c1][1] - a[c2][1];
    return sqrt(dx * dx + dy * dy);
    };
    int b = 0;
    double dis, dx, dy;
    vector<double>opt2(2);
    vector<double>opt3(4);
    vector<uint8_t>visited(500, 0);
    double shor = 9007199254049;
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
        shor = 9007199254049;
        }
    bool improved = true;
    vector<int>::iterator it1, it2, it3;
    int u1, u2, v1, v2, w1, w2, dx1, dx2, dx3, dy1, dy2, dy3;
    double dis1, dis2, dis3;
    while (improved) {
        improved = false;
        for (int i = 0; i < 497; i++) {
            for (int k = i + 2; k < 499; k++) {
                for (int j = 0; j < 4; j++) {
                    if (j == 0) {
                        x1 = a[used[i]][0];
                        y1 = a[used[i]][1];
                        x2 = a[used[k]][0];
                        y2 = a[used[k]][1];
                    }
                    else if (j == 1) {
                        x1 = a[used[i + 1]][0];
                        y1 = a[used[i + 1]][1];
                        x2 = a[used[k + 1]][0];
                        y2 = a[used[k + 1]][1];
                    }
                    else if (j == 2) {
                        x1 = a[used[i]][0];
                        y1 = a[used[i]][1];
                        x2 = a[used[i + 1]][0];
                        y2 = a[used[i + 1]][1];
                    }
                    else {
                        x1 = a[used[k]][0];
                        y1 = a[used[k]][1];
                        x2 = a[used[k + 1]][0];
                        y2 = a[used[k + 1]][1];
                    }
                    opt2[j >> 1] = sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)) + opt2[j >> 1];
                }
                if (opt2[0] - opt2[1] + 1e-09 < 0) {
                    reverse(used.begin() + i + 1, used.begin() + k + 1);
                    improved = true;
                }
                opt2 = {0,0};
            }
        }
        if (improved == false) {
            for (int i = 0; i < 497; i++) {
                for (int j = i + 1; j < 498; j++) {
                    for (int k = j + 1; k < 499; k++) {
                        it1 = used.begin() + i + 1;
                        it2 = used.begin() + j + 1;
                        it3 = used.begin() + k + 1;
                        u1 = used[i];
                        u2 = used[i + 1];
                        v1 = used[j];
                        v2 = used[j + 1];
                        w1 = used[k];
                        w2 = used[k + 1];
                        dis1 = distance(u2, u1);
                        dis2 = distance(v2, v1);
                        dis3 = distance(w2, w1);
                        dis = dis1 + dis2 + dis3;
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
    cout << "const total = " << total << ";\n";
    cout << "const pts = [";
    for (int i = 0; i < 500; i++)
        cout << "[" << a[i][0] << "," << a[i][1] << "]" << (i < 499 ? "," : "");
    cout << "];\nconst used = [";
    for (int i = 0; i < 500; i++)
        cout << used[i] << (i < 499 ? "," : "");
    cout << "];\n";
}
