#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
int a[N], l[N], r[N], n, rt, tot;
int work(int &x, int v)
{
    if (!x)
    {
        x = ++tot;
        a[x] = v;
        return 1;
    }
    if (v == a[x])
        return 1;
    if (v < a[x])
        return work(l[x], v) + 1;
    return work(r[x], v) + 1;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        cout << work(rt, x) << " ";
    }
}
