#include <bits/stdc++.h>
using namespace std;
struct group
{
    long long x, w;
};
vector<group> read(int n)
{
    vector<group> a;
    while (n--)
    {
        long long x;
        scanf("%lld", &x);
        if (a.empty() || a.back().x != x)
            a.push_back({x, 1});
        else
            ++a.back().w;
    }
    return a;
}
int main()
{
    int n, m;
    long long h;
    cin >> n >> m >> h;
    auto a = read(n), b = read(m);
    long long ans = LLONG_MAX, cnt = 0;
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size())
    {
        long long x = a[i].x - b[j].x, w = a[i].w * b[j].w, d = x * x + h * h;
        if (d < ans)
            ans = d, cnt = w;
        else if (d == ans)
            cnt += w;
        if (x <= 0)
            ++i;
        if (x >= 0)
            ++j;
    }
    cout << ans << ' ' << cnt << '\n';
}
