#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
struct line
{
    long long a, b;
    long long val(int x)
    {
        return a * x + b;
    }
} f[N * 2];
int t[2][N * 4];
void insert(int a[], int p, int l, int r, int i)
{
    if (!a[p])
    {
        a[p] = i;
        return;
    }
    int mid = (l + r) / 2;
    if (f[i].val(mid) > f[a[p]].val(mid))
        swap(i, a[p]);
    if (l == r)
        return;
    if (f[i].val(l) > f[a[p]].val(l))
        insert(a, p * 2, l, mid, i);
    else if (f[i].val(r) > f[a[p]].val(r))
        insert(a, p * 2 + 1, mid + 1, r, i);
}
long long query(int a[], int p, int l, int r, int x)
{
    if (!a[p])
        return LLONG_MIN;
    long long ans = f[a[p]].val(x);
    if (l == r)
        return ans;
    int mid = (l + r) / 2;
    if (x <= mid)
        return max(ans, query(a, p * 2, l, mid, x));
    return max(ans, query(a, p * 2 + 1, mid + 1, r, x));
}
int main()
{
    int M, q, tot = 0;
    cin >> M >> q;
    while (q--)
    {
        int op;
        scanf("%d", &op);
        if (op == 1)
        {
            long long a, b;
            scanf("%lld%lld", &a, &b);
            f[++tot] = {a, b};
            insert(t[0], 1, 0, M, tot);
            f[++tot] = {-a, -b};
            insert(t[1], 1, 0, M, tot);
        }
        else
        {
            int x;
            scanf("%d", &x);
            if (!tot)
                puts("EMPTY");
            else
                printf("%lld %lld\n", -query(t[1], 1, 0, M, x), query(t[0], 1, 0, M, x));
        }
    }
}
