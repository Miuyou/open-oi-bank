#include <bits/stdc++.h>
using namespace std;
class Jar
{
    int cap, now;

public:
    Jar(int c, int a) : cap(c), now(a) {}
    int pour(Jar &y, int d)
    {
        if (this == &y)
            return 0;
        d = min({d, now, y.cap - y.now});
        now -= d;
        y.now += d;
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
        int x, y, d;
        cin >> x >> y >> d;
        cout << a[x - 1].pour(a[y - 1], d) << '\n';
    }
    for (int i = 0; i < n; ++i)
    {
        if (i)
            cout << ' ';
        cout << a[i].left();
    }
}
