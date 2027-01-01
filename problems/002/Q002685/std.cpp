#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, D, L;
    cin >> n >> D >> L;
    vector<pair<int, int>> e = {{0, 0}, {D - L + 1, 0}};
    while (n--)
    {
        int l, r, w;
        scanf("%d%d%d", &l, &r, &w);
        int a = max(0, r - L), b = min(l, D - L);
        if (a > b)
            continue;
        e.push_back({a, w});
        e.push_back({b + 1, -w});
    }
    sort(e.begin(), e.end());
    long long sum = 0, best = LLONG_MIN;
    int last = 0, pos = 0, cnt = 0;
    for (auto [x, w] : e)
    {
        if (x > last)
        {
            if (sum > best)
            {
                best = sum;
                pos = last;
                cnt = x - last;
            }
            else if (sum == best)
                cnt += x - last;
        }
        sum += w;
        last = x;
    }
    cout << best << " " << pos << " " << cnt;
}
