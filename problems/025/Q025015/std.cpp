#include <bits/stdc++.h>
using namespace std;
const long long P = 1000000007;

class Path
{
    long long x = 1, y = 0, s = 0;
    Path(long long a, long long b, long long c)
    {
        x = (a % P + P) % P;
        y = (b % P + P) % P;
        s = (c % P + P) % P;
    }

public:
    Path() = default;
    Path join(const Path &b) const
    {
        return Path(x + b.x, y + b.y, s + b.s + x * b.y);
    }
    Path turn() const
    {
        return Path(-y, x, s - x * y);
    }
    Path back() const
    {
        return Path(-x, -y, x * y - s);
    }
    long long score() const
    {
        return s;
    }
};

int main()
{
    int n, q;
    cin >> n >> q;
    vector<Path> a(n + 1);
    while (q--)
    {
        int op, i, j;
        cin >> op >> i >> j;
        if (op == 1)
        {
            int k;
            cin >> k;
            a[i] = a[j].join(a[k]);
        }
        else if (op == 2)
        {
            a[i] = a[j].turn();
        }
        else
        {
            a[i] = a[j].back();
        }
        cout << a[i].score() << '\n';
    }
}
