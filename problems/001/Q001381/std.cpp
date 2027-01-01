#include <bits/stdc++.h>
using namespace std;
int l[3010], r[3010], c[1000010];
long long s[1000010];
int main()
{
    int n, d, q;
    cin >> n >> d >> q;
    for (int i = 1; i <= n; ++i)
        cin >> l[i] >> r[i];
    for (int i = 1; i <= n; ++i)
        for (int j = i + 1; j <= n; ++j)
        {
            int t = min(r[i], r[j]) - max(l[i], l[j]) + 1;
            if (t > 0)
                c[t]++;
        }
    for (int k = d; k >= 1; --k)
    {
        c[k] += c[k + 1];
        s[k] = s[k + 1] + c[k];
    }
    while (q--)
    {
        int k;
        cin >> k;
        cout << c[k] << " " << s[k] << "\n";
    }
}
