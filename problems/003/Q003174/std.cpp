#include <bits/stdc++.h>
using namespace std;
int a[1000010];
vector<pair<int, int>> ans;
int main()
{
    int n, k;
    cin >> n >> k;
    int l = 1, s = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        s += a[i];
        while (s > k)
            s -= a[l++];
        if (s == k)
        {
            ans.push_back({l, i});
            l = i + 1;
            s = 0;
        }
    }
    cout << ans.size() << "\n";
    for (auto [x, y] : ans)
        printf("%d %d\n", x, y);
}
