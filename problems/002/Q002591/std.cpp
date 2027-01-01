#include <bits/stdc++.h>
using namespace std;
int L, R, cnt, mx;
void query(int l, int r)
{
    if (L <= l && r <= R)
    {
        cnt++;
        mx = max(mx, r - l + 1);
        return;
    }
    int mid = l + (r - l) / 2;
    if (L <= mid)
        query(l, mid);
    if (R > mid)
        query(mid + 1, r);
}
int main()
{
    int n, q;
    cin >> n >> q;
    while (q--)
    {
        scanf("%d%d", &L, &R);
        cnt = mx = 0;
        query(1, n);
        printf("%d %d\n", cnt, mx);
    }
}
