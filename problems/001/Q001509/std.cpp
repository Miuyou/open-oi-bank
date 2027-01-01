#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
pair<int, int> a[N];
int b[N], pos[N];
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].first;
        a[i].second = i;
    }
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i)
    {
        pos[i] = a[i].second;
        b[pos[i]] = i;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (b[i] == i)
            continue;
        int j = pos[i];
        pos[b[i]] = j;
        pos[i] = i;
        swap(b[i], b[j]);
        ++ans;
    }
    cout << ans;
}
