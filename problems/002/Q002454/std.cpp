#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, l, h;
    cin >> n >> l >> h;
    vector<int> a(n);
    for (auto &x : a)
        cin >> x;
    long long s = 0, t = 0;
    for (auto x : a)
    {
        x = max(x, l);
        s += x;
    }
    for (auto &x : a)
    {
        x = min(x, h);
        t += x;
    }
    cout << s << ' ' << t << '\n';
    for (int i = 0; i < n; ++i)
    {
        if (i)
            cout << ' ';
        cout << a[i];
    }
}
