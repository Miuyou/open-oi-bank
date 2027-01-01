#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct Edge
{
    int d, c;
} e[N];
bool cmp(Edge x, Edge y)
{
    return x.c < y.c;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        scanf("%d%d", &e[i].d, &e[i].c);
    sort(e + 1, e + m + 1, cmp);
    long long ans = 0;
    int g = n;
    for (int i = 1; i <= m; ++i)
    {
        int h = gcd(g, e[i].d);
        ans += 1LL * (g - h) * e[i].c;
        g = h;
    }
    cout << (g == 1 ? ans : -1);
}
