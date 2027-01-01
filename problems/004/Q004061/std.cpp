#include <bits/stdc++.h>
using namespace std;
const int N = 50000 + 10;
int n, len, a[N];
vector<int> b[N];
void build(int id)
{
    b[id].clear();
    for (int i = id * len + 1; i <= min(n, (id + 1) * len); ++i)
        b[id].push_back(a[i]);
    sort(b[id].begin(), b[id].end());
}
int main()
{
    int q, last = 0;
    cin >> n >> q;
    len = sqrt(n);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 0; i * len < n; ++i)
        build(i);
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        x ^= last;
        y ^= last;
        if (op == 1)
        {
            a[x] = y;
            build((x - 1) / len);
            continue;
        }
        int p;
        scanf("%d", &p);
        int w = a[p ^ last], l = 1, r = 0;
        while (x <= y)
        {
            if ((x - 1) % len == 0 && x + len - 1 <= y)
            {
                auto &v = b[(x - 1) / len];
                l += v.end() - upper_bound(v.begin(), v.end(), w);
                r += v.end() - lower_bound(v.begin(), v.end(), w);
                x += len;
            }
            else
            {
                l += a[x] > w;
                r += a[x] >= w;
                ++x;
            }
        }
        last = l;
        printf("%d %d\n", l, r);
    }
}
