#include <bits/stdc++.h>
using namespace std;
map<pair<int, int>, long long> a;
int main()
{
    int n, q;
    cin >> n >> q;
    while (q--)
    {
        int x, y, v;
        scanf("%d%d%d", &x, &y, &v);
        a[{x, y}] += v;
    }
    int cnt = 0;
    bool up = true, low = true, sym = true;
    for (auto [pos, v] : a)
    {
        if (v == 0)
            continue;
        auto [x, y] = pos;
        if (x > y)
            up = false;
        if (x < y)
            low = false;
        if (x == y && v == 1)
            ++cnt;
        auto it = a.find({y, x});
        if (it == a.end() || it->second != v)
            sym = false;
    }
    cout << (cnt == n && up && low) << " " << up << " " << low << " " << sym;
}
