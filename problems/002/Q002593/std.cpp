#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int t[N * 4], L, R, k;
void build(int p, int l, int r)
{
    if (l == r)
    {
        scanf("%d", &t[p]);
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    t[p] = max(t[p * 2], t[p * 2 + 1]);
}
int find(int p, int l, int r)
{
    if (r < L || l > R || t[p] < k)
        return 0;
    if (l == r)
    {
        t[p] -= k;
        return l;
    }
    int mid = (l + r) / 2;
    int x = find(p * 2, l, mid);
    if (!x)
        x = find(p * 2 + 1, mid + 1, r);
    t[p] = max(t[p * 2], t[p * 2 + 1]);
    return x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        scanf("%d%d%d", &L, &R, &k);
        printf("%d\n", find(1, 1, n));
    }
}
