#include <bits/stdc++.h>
using namespace std;
struct photo
{
    int a, b;
} p[200010];
bool cmp(photo x, photo y)
{
    bool u = x.a <= x.b, v = y.a <= y.b;
    if (u != v)
        return u;
    if (u)
        return x.a < y.a;
    return x.b > y.b;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &p[i].a, &p[i].b);
    sort(p + 1, p + n + 1, cmp);
    long long a = 0, b = 0;
    for (int i = 1; i <= n; ++i)
    {
        a += p[i].a;
        b = max(b, a) + p[i].b;
    }
    cout << b;
}
