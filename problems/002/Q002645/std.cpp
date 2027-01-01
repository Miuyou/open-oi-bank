#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int last[N];
map<pair<int, int>, pair<int, int>> a;
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op, x, y, v;
        scanf("%d%d", &op, &x);
        if (op == 2)
        {
            last[x] = i;
            continue;
        }
        scanf("%d", &y);
        if (x > y)
            swap(x, y);
        if (op == 1)
        {
            scanf("%d", &v);
            a[{x, y}] = {i, v};
        }
        else
        {
            auto it = a.find({x, y});
            if (it == a.end() || it->second.first <= max(last[x], last[y]))
                puts("0 0");
            else
                printf("1 %d\n", it->second.second);
        }
    }
}
