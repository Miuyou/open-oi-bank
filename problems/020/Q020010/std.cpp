#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], last[N], st[N], len[N], pos[N];
vector<int> v;
void change(int x, int y)
{
    v.push_back(x);
    v.push_back(y);
    swap(a[x], a[y]);
}
void down(int x, int m)
{
    while (x * 2 <= m)
    {
        int y = x * 2;
        if (y < m && a[y + 1] > a[y])
            ++y;
        if (a[y] <= a[x])
            break;
        change(x, y);
        x = y;
    }
}
void finish(int i, int t)
{
    if (t - st[i] > len[i])
    {
        len[i] = t - st[i];
        pos[i] = st[i];
    }
    st[i] = t;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = n / 2; i; --i)
    {
        v.clear();
        down(i, n);
    }
    for (int i = 1; i <= n; ++i)
        last[i] = a[i];
    for (int t = 1; t < n; ++t)
    {
        int m = n - t + 1;
        v.clear();
        change(1, m);
        down(1, m - 1);
        for (int i : v)
            if (a[i] != last[i])
            {
                finish(i, t);
                last[i] = a[i];
            }
    }
    for (int i = 1; i <= n; ++i)
    {
        finish(i, n);
        cout << len[i] << " " << pos[i] << "\n";
    }
}
