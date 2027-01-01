#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N];
vector<int> pos[N];
int main()
{
    int m, q, n = 0;
    cin >> m >> q;
    while (q--)
    {
        int op, x, k;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            a[++n] = x;
            pos[x].push_back(n);
        }
        else if (op == 2)
        {
            while (x-- && n)
                pos[a[n--]].pop_back();
        }
        else
        {
            scanf("%d", &k);
            int s = pos[x].size();
            printf("%d\n", s < k ? 0 : pos[x][s - k]);
        }
    }
}
