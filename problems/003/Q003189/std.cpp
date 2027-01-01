#include <bits/stdc++.h>
using namespace std;
vector<int> a, low, high, flat;
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 0; i < n; ++i)
    {
        int x;
        scanf("%d", &x);
        if (i)
        {
            int y = a.back();
            if (x == y)
                flat.push_back(x);
            else
            {
                low.push_back(min(x, y));
                high.push_back(max(x, y));
            }
        }
        a.push_back(x);
    }
    sort(a.begin(), a.end());
    sort(low.begin(), low.end());
    sort(high.begin(), high.end());
    sort(flat.begin(), flat.end());
    while (q--)
    {
        int h;
        scanf("%d", &h);
        if (binary_search(flat.begin(), flat.end(), h))
        {
            puts("INF");
            continue;
        }
        int ans = upper_bound(a.begin(), a.end(), h) - lower_bound(a.begin(), a.end(), h);
        ans += lower_bound(low.begin(), low.end(), h) - low.begin();
        ans -= upper_bound(high.begin(), high.end(), h) - high.begin();
        printf("%d\n", ans);
    }
}
