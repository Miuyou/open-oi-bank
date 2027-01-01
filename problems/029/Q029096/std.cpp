#include <bits/stdc++.h>
using namespace std;

uint64_t m, q, r;

void add(uint64_t x)
{
    if (r >= m - x)
    {
        r -= m - x;
        ++q;
    }
    else
        r += x;
}

int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        uint64_t s, a, b;
        cin >> m >> s >> a >> b;
        q = r = 0;
        for (int i = 63; i >= 0; --i)
        {
            q += q;
            add(r);
            if ((b >> i) & 1)
                add(a);
        }
        add(s);
        cout << q << ' ' << r << '\n';
    }
}
