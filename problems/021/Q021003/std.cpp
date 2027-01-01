#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
struct node
{
    int t, x;
} a[N];
int f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i].t >> a[i].x;
    sort(a + 1, a + n + 1, [](node u, node v)
         { return u.t < v.t; });
    int d = 0;
    for (int i = 1; i <= n;)
    {
        int j = i;
        while (j <= n && a[j].t == a[i].t)
            ++j;
        ++d;
        while (i < j)
            a[i++].t = d;
    }
    sort(a + 1, a + n + 1, [](node u, node v)
         {
        if(u.x!=v.x)return u.x<v.x;
        return u.t<v.t; });
    int len = 0;
    for (int i = 1; i <= n;)
    {
        int j = i + 1;
        while (j <= n && a[j].x == a[i].x && a[j].t == a[i].t)
            ++j;
        if (i > 1 && a[i].x == a[i - 1].x && a[i].t == a[i - 1].t + 1)
            ++len;
        else
            len = 1;
        ++f[len];
        i = j;
    }
    for (int i = d - 1; i; --i)
        f[i] += f[i + 1];
    for (int i = 1; i <= d; ++i)
        cout << f[i] << (i == d ? '\n' : ' ');
}
