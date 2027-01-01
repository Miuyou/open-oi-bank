#include <bits/stdc++.h>
using namespace std;
const int L = 150;
long long s[L], w[L], c[2 * L + 12];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        string a;
        cin >> a;
        reverse(a.begin(), a.end());
        int m = a.size();
        for (int j = 0; j < m; ++j)
        {
            int d = a[j] - '0';
            if (!d)
                continue;
            for (int k = 0; k < L; ++k)
                c[j + k] += d * w[k];
        }
        for (int k = 0; k < L; ++k)
        {
            if (k < m)
                s[k] += a[k] - '0';
            w[k] += s[k];
        }
    }
    int h = 2 * L + 10;
    for (int i = 0; i < h; ++i)
    {
        c[i + 1] += c[i] / 10;
        c[i] %= 10;
    }
    while (h && c[h] == 0)
        --h;
    for (int i = h; i >= 0; --i)
        cout << c[i];
}
