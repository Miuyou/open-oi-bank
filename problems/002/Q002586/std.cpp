#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int n, a[N], b[N], c[N];
void add(int x)
{
    for (int i = x; i <= n; i += i & -i)
        c[i]++;
}
int sum(int x)
{
    int s = 0;
    for (int i = x; i; i -= i & -i)
        s += c[i];
    return s;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        b[i] = a[i];
    }
    sort(b + 1, b + n + 1);
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        int p = lower_bound(b + 1, b + n + 1, a[i]) - b;
        s += i - 1 - sum(p);
        add(p);
    }
    long long ans = s;
    int pos = 1, cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (s < ans)
        {
            ans = s;
            pos = i;
            cnt = 1;
        }
        else if (s == ans)
            cnt++;
        int l = lower_bound(b + 1, b + n + 1, a[i]) - b;
        int r = upper_bound(b + 1, b + n + 1, a[i]) - b;
        s += n - r + 1 - (l - 1);
    }
    cout << ans << " " << pos << " " << cnt;
}
