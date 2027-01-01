#include <bits/stdc++.h>
using namespace std;
map<int, int> a;
int digit(int p)
{
    return prev(a.upper_bound(p))->second;
}
void join(int p)
{
    auto it = a.find(p);
    if (it != a.begin() && it->second == prev(it)->second)
        a.erase(it);
}
void paint(int l, int r, int x)
{
    if (l == r)
        return;
    int y = digit(r);
    a[l] = x;
    a[r] = y;
    join(r);
    join(l);
}
int main()
{
    string s;
    int q;
    cin >> s >> q;
    int n = s.size(), sum = 0, last = -1;
    for (int i = 0; i < n; ++i)
    {
        int x = s[n - 1 - i] - '0';
        if (x != last)
            a[i] = x;
        last = x;
        sum += x;
    }
    if (last)
        a[n] = 0;
    while (q--)
    {
        char op;
        int d;
        cin >> op >> d;
        int v = op == '+' ? 1 : -1;
        if (v == 1 || d < a.rbegin()->first)
        {
            auto it = prev(a.upper_bound(d));
            int x = v == 1 ? 9 : 0;
            int p = it->second == x ? next(it)->first : d;
            int y = digit(p);
            paint(d, p, 9 - x);
            paint(p, p + 1, y + v);
            sum += v * (1 - 9 * (p - d));
        }
        cout << max(1, a.rbegin()->first) << " " << sum << "\n";
    }
}
