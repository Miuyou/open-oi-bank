#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int a[N], id[N], tmp[N], cnt[N];
long long ans[N];
void solve(int l, int r)
{
    if (l == r)
        return;
    int mid = (l + r) / 2;
    solve(l, mid);
    solve(mid + 1, r);
    int i = l;
    long long sum = 0;
    for (int j = mid + 1; j <= r; ++j)
    {
        int u = id[j];
        while (i <= mid && a[id[i]] < a[u])
            sum += id[i++];
        cnt[u] += i - l;
        ans[u] += 1LL * (i - l) * u - sum;
    }
    i = l;
    int j = mid + 1;
    for (int k = l; k <= r; ++k)
    {
        if (j > r || (i <= mid && a[id[i]] <= a[id[j]]))
            tmp[k] = id[i++];
        else
            tmp[k] = id[j++];
    }
    for (int k = l; k <= r; ++k)
        id[k] = tmp[k];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        id[i] = i;
    }
    solve(1, n);
    for (int i = 1; i <= n; ++i)
        printf("%d %lld\n", cnt[i], ans[i]);
}
