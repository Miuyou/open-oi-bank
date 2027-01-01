#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long C;
    cin >> n >> C;
    vector<pair<int, int>> a;
    while (n--)
    {
        int l, r, w;
        scanf("%d%d%d", &l, &r, &w);
        a.push_back({l, w});
        a.push_back({r + 1, -w});
    }
    sort(a.begin(), a.end());
    int last = 1, days = 0;
    long long sum = 0, ans = 0;
    for (auto [x, w] : a)
    {
        ans += (x - last) * min(sum, C);
        if (sum >= C)
            days += x - last;
        sum += w;
        last = x;
    }
    cout << ans << " " << days;
}
