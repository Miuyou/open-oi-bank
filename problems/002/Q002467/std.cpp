#include <bits/stdc++.h>
using namespace std;
class Jar
{
    int cap, now;

public:
    Jar(int c, int a) : cap(c), now(min(c, a)) {}
    int add(int d)
    {
        d = min(d, cap - now);
        now += d;
        return d;
    }
    int take(int d)
    {
        d = min(d, now);
        now -= d;
        return d;
    }
    int left() const { return now; }
};
int main()
{
    int n, q;
    cin >> n >> q;
    vector<Jar> a;
    for (int i = 0; i < n; ++i)
    {
        int c, x;
        cin >> c >> x;
        a.emplace_back(c, x);
    }
    while (q--)
    {
        char t;
        int i, d;
        cin >> t >> i >> d;
        if (t == 'A')
            cout << a[i - 1].add(d) << '\n';
        else
            cout << a[i - 1].take(d) << '\n';
    }
    for (int i = 0; i < n; ++i)
    {
        if (i)
            cout << ' ';
        cout << a[i].left();
    }
}
