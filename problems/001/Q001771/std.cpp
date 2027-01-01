#include <bits/stdc++.h>
using namespace std;
priority_queue<pair<long long, int>> a[3];
int main()
{
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        char op;
        long long t;
        cin >> op >> t;
        if (op == 'A')
        {
            int v, c;
            cin >> v >> c;
            a[c].push({v - c * t, -i});
        }
        else
        {
            int p = 0;
            pair<long long, int> best = {-1, 0};
            for (int c = 1; c <= 2; ++c)
            {
                if (a[c].empty())
                    continue;
                auto cur = a[c].top();
                cur.first += c * t;
                if (cur > best)
                {
                    best = cur;
                    p = c;
                }
            }
            if (!p)
                puts("0 0");
            else
            {
                printf("%d %lld\n", -best.second, best.first);
                a[p].pop();
            }
        }
    }
}
