#include <bits/stdc++.h>
using namespace std;
long long s[200005];

int main()
{
    int n, q, b, w;
    cin >> n >> q >> b >> w;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s[i] = s[i - 1] + x;
    }
    int t = b / w;
    while (q--)
    {
        int p, k;
        cin >> p >> k;
        if (p + t - 1 > n)
            cout << "OUT\n";
        else if (t == k)
            cout << "EXACT\n";
        else if (s[p + t - 1] == s[p + k - 1])
            cout << "SAME\n";
        else
            cout << "DIFF\n";
    }
}
