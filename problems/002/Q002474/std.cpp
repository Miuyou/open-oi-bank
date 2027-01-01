#include <bits/stdc++.h>
using namespace std;
struct tank
{
    long long w, s;
} a[200010];
bool higher(tank x, tank y)
{
    return (__int128)x.s * y.w > (__int128)y.s * x.w;
}
int main()
{
    int n, t = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        t++;
        cin >> a[t].w >> a[t].s;
        while (t > 1 && higher(a[t - 1], a[t]))
        {
            a[t - 1].w += a[t].w;
            a[t - 1].s += a[t].s;
            t--;
        }
    }
    cout << t << "\n";
    for (int i = 1; i <= t; ++i)
        cout << a[i].w << " " << a[i].s << "\n";
}
