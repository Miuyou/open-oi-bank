#include <bits/stdc++.h>
using namespace std;
long long a[300010];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i)
        scanf("%lld", &a[i]);
    set<pair<long long, long long>> ans;
    for (int i = 0; i < 3; ++i)
        for (int j = i + 1; j < 3; ++j)
        {
            if ((a[j] - a[i]) % (j - i))
                continue;
            long long d = (a[j] - a[i]) / (j - i), b = a[i] - i * d;
            int bad = 0;
            for (int k = 0; k < n; ++k)
                bad += a[k] != b + k * d;
            if (bad <= 1)
                ans.insert({b, d});
        }
    cout << ans.size() << "\n";
}
