#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 200005;

struct Point {
    int x, y;
    int y_min;
    int y_max;
};

Point P[MAXN];
Point tempL[MAXN], tempR[MAXN];

int bit_min[MAXN];
int bit_max[MAXN];
int bit_sum[MAXN];
int N_points;

void update_min(int idx, int val) {
    for (; idx <= N_points; idx += idx & -idx) {
        bit_min[idx] = min(bit_min[idx], val);
    }
}

int query_min(int idx) {
    int res = N_points + 1;
    for (; idx > 0; idx -= idx & -idx) {
        res = min(res, bit_min[idx]);
    }
    return res;
}

void reset_min(int idx) {
    for (; idx <= N_points; idx += idx & -idx) {
        bit_min[idx] = N_points + 1;
    }
}

void update_max(int idx, int val) {
    for (; idx <= N_points; idx += idx & -idx) {
        bit_max[idx] = max(bit_max[idx], val);
    }
}

int query_max(int idx) {
    int res = 0;
    for (; idx > 0; idx -= idx & -idx) {
        res = max(res, bit_max[idx]);
    }
    return res;
}

void reset_max(int idx) {
    for (; idx <= N_points; idx += idx & -idx) {
        bit_max[idx] = 0;
    }
}

void update_sum(int idx, int val) {
    for (; idx <= N_points; idx += idx & -idx) {
        bit_sum[idx] += val;
    }
}

int query_sum(int idx) {
    int res = 0;
    for (; idx > 0; idx -= idx & -idx) {
        res += bit_sum[idx];
    }
    return res;
}

long long ans = 0;

void solve(int l, int r) {
    if (l == r) return;
    int mid = l + (r - l) / 2;
    solve(l, mid);
    solve(mid + 1, r);

    int lenL = mid - l + 1;
    int lenR = r - mid;
    for (int i = 0; i < lenL; i++) tempL[i] = P[l + i];
    for (int i = 0; i < lenR; i++) tempR[i] = P[mid + 1 + i];

    for (int i = lenL - 1; i >= 0; i--) {
        tempL[i].y_min = query_min(N_points - tempL[i].y);
        update_min(N_points - tempL[i].y + 1, tempL[i].y);
    }
    for (int i = 0; i < lenL; i++) {
        reset_min(N_points - tempL[i].y + 1);
    }

    for (int i = 0; i < lenR; i++) {
        tempR[i].y_max = query_max(tempR[i].y - 1);
        update_max(tempR[i].y, tempR[i].y);
    }
    for (int i = 0; i < lenR; i++) {
        reset_max(tempR[i].y);
    }

    sort(tempL, tempL + lenL, [](const Point& a, const Point& b) {
        return a.y_min > b.y_min;
    });

    sort(tempR, tempR + lenR, [](const Point& a, const Point& b) {
        return a.y > b.y;
    });

    int j = 0;
    for (int i = 0; i < lenR; i++) {
        while (j < lenL && tempL[j].y_min > tempR[i].y) {
            update_sum(tempL[j].y, 1);
            j++;
        }
        int lower = max(0, tempR[i].y_max);
        ans += query_sum(tempR[i].y - 1) - query_sum(lower);
    }

    for (int k = 0; k < j; k++) {
        update_sum(tempL[k].y, -1);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> N_points)) return 0;

    vector<int> ys;
    for (int i = 0; i < N_points; i++) {
        cin >> P[i].x >> P[i].y;
        ys.push_back(P[i].y);
    }

    sort(ys.begin(), ys.end());
    for (int i = 0; i < N_points; i++) {
        P[i].y = lower_bound(ys.begin(), ys.end(), P[i].y) - ys.begin() + 1;
    }

    sort(P, P + N_points, [](const Point& a, const Point& b) {
        return a.x < b.x;
    });

    for (int i = 1; i <= N_points; i++) {
        bit_min[i] = N_points + 1;
        bit_max[i] = 0;
        bit_sum[i] = 0;
    }

    solve(0, N_points - 1);

    cout << ans << "\n";

    return 0;
}
