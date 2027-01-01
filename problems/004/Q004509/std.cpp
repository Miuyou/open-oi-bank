#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
pair<int, int> p[N];
int ans[N];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 0; i < n; ++i)
    {
        scanf("%d", &p[i].first);
        p[i].second = i;
    }
    sort(p, p + n);
    for (int i = 0, j; i < n; i = j)
    {
        j = i + 1;
        while (j < n && p[j].first == p[i].first)
            j++;
        m = max(m, j - i);
    }
    for (int i = 0; i < n; ++i)
        ans[p[i].second] = p[(i + m) % n].first;
    cout << max(0, 2 * m - n) << "\n";
    for (int i = 0; i < n; ++i)
        printf("%d%c", ans[i], i == n - 1 ? '\n' : ' ');
}
