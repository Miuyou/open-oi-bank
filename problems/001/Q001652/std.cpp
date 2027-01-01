#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
pair<int, int> a[N];
int ans[N];
int main()
{
    int n, k, d;
    cin >> n >> k >> d;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i].first);
        a[i].second = i;
    }
    sort(a + 1, a + n + 1);
    int m = (n + k - 1) / k, l = 1;
    for (int i = 1; i <= n; ++i)
    {
        while (a[i].first - a[l].first >= d)
            ++l;
        m = max(m, i - l + 1);
    }
    for (int i = 1; i <= n; ++i)
        ans[a[i].second] = (i - 1) % m + 1;
    cout << m << "\n";
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i == n ? '\n' : ' ');
}
