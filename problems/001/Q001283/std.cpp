#include <bits/stdc++.h>
using namespace std;
int l[5010], r[5010];
int main()
{
    int n, a = 0, b = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
        {
            int cnt = (l[i] <= j && j <= r[i]) + (l[j] <= i && i <= r[j]);
            if (cnt == 2)
                ++a;
            if (cnt == 1)
                ++b;
        }
    cout << a << " " << b << "\n";
}
