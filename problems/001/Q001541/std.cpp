#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
struct node
{
    int x, id;
} a[N], b[N];
long long cnt, ans;
void work(int l, int r)
{
    if (l == r)
        return;
    int mid = (l + r) / 2;
    work(l, mid);
    work(mid + 1, r);
    int i = l, j = mid + 1;
    long long sum = 1LL * (l + mid) * (mid - l + 1) / 2;
    for (int k = l; k <= r; ++k)
    {
        if (j > r || (i <= mid && a[i].x <= a[j].x))
        {
            sum -= a[i].id;
            b[k] = a[i++];
        }
        else
        {
            cnt += mid - i + 1;
            ans += 1LL * (mid - i + 1) * a[j].id - sum;
            b[k] = a[j++];
        }
    }
    for (int k = l; k <= r; ++k)
        a[k] = b[k];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i].x);
        a[i].id = i;
    }
    work(1, n);
    cout << cnt << " " << ans;
}
