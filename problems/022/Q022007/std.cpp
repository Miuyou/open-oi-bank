#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, a[N], p[N], tr[N];
map<int, vector<int>> pos;
void add(int x)
{
    for (; x <= n; x += x & -x)
        ++tr[x];
}
int sum(int x)
{
    int s = 0;
    for (; x; x -= x & -x)
        s += tr[x];
    return s;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = n; i >= 1; --i)
        pos[a[i]].push_back(i);
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int b;
        cin >> b;
        auto &v = pos[b];
        if (v.empty())
        {
            cout << -1;
            return 0;
        }
        p[i] = v.back();
        v.pop_back();
        ans += i - 1 - sum(p[i]);
        add(p[i]);
    }
    int mx = 0;
    for (int i = 1; i < n; ++i)
    {
        int c;
        cin >> c;
        mx = max(mx, p[i]);
        if (mx > i)
            ans += c;
    }
    cout << ans;
}
