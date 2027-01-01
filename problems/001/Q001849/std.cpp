#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct node
{
    int l, r, d;
};
node que[N];
int pos[N];
int main()
{
    int n, l = 0, r = 1, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        pos[x] = i;
    }
    que[0] = {1, n, 0};
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        node a = que[l++];
        int p = pos[x];
        if (p < a.l || p > a.r)
        {
            puts("-1");
            return 0;
        }
        ans = a.d;
        if (a.l < p)
            que[r++] = {a.l, p - 1, a.d + 1};
        if (p < a.r)
            que[r++] = {p + 1, a.r, a.d + 1};
    }
    cout << ans;
}
