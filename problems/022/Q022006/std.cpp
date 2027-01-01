#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n;
long long l, r, s[N];
bool f[N];
bool check(int d)
{
    multiset<long long> q;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (f[i - 1])
            q.insert(s[i - 1]);
        int j = i - d - 1;
        if (j >= 0 && f[j])
            q.erase(q.find(s[j]));
        auto it = q.lower_bound(s[i] - r);
        f[i] = it != q.end() && *it <= s[i] - l;
    }
    return f[n];
}
int main()
{
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s[i] = s[i - 1] + x;
    }
    if (!check(n))
    {
        cout << -1;
        return 0;
    }
    int a = 1, b = n;
    while (a < b)
    {
        int mid = (a + b) / 2;
        if (check(mid))
            b = mid;
        else
            a = mid + 1;
    }
    cout << a;
}
