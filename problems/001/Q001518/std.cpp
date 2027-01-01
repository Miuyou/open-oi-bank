#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
struct book
{
    int h, w, id;
} a[N], b[N];
long long ans[N];
void solve(int l, int r)
{
    if (l == r)
        return;
    int mid = (l + r) / 2;
    solve(l, mid);
    solve(mid + 1, r);
    long long sum = 0;
    for (int i = l; i <= mid; ++i)
        sum += a[i].w;
    int i = l, j = mid + 1;
    for (int k = l; k <= r; ++k)
    {
        if (j > r || (i <= mid && a[i].h <= a[j].h))
        {
            sum -= a[i].w;
            b[k] = a[i++];
        }
        else
        {
            ans[a[j].id] += sum;
            b[k] = a[j++];
        }
    }
    copy(b + l, b + r + 1, a + l);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &a[i].h, &a[i].w);
        a[i].id = i;
    }
    solve(1, n);
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", ans[i], i == n ? '\n' : ' ');
}
