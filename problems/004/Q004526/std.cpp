#include <bits/stdc++.h>
using namespace std;
class Jar
{
    int cap, now, out = 0, in = 0;

public:
    Jar(int c, int a) : cap(c), now(a) {}
    int book(Jar &y, int d)
    {
        d = min({d, now - out, y.cap - y.now - y.in});
        out += d;
        y.in += d;
        return d;
    }
    void finish()
    {
        now = now - out + in;
        out = in = 0;
    }
    int left() const { return now; }
};
int main()
{
    int n, m;
    cin >> n >> m;
    vector<Jar> a;
    for (int i = 0; i < n; ++i)
    {
        int c, x;
        cin >> c >> x;
        a.emplace_back(c, x);
    }
    while (m--)
    {
        int k;
        cin >> k;
        long long total = 0;
        vector<int> id;
        while (k--)
        {
            int x, y, d;
            cin >> x >> y >> d;
            total += a[x - 1].book(a[y - 1], d);
            id.push_back(x - 1);
            id.push_back(y - 1);
        }
        for (int i : id)
            a[i].finish();
        cout << total << '\n';
    }
    for (int i = 0; i < n; ++i)
    {
        if (i)
            cout << ' ';
        cout << a[i].left();
    }
}
