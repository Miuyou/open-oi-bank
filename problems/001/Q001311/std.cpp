#include <bits/stdc++.h>
using namespace std;
int m[12], b[12];

int main()
{
    int d, q;
    cin >> d >> q;
    for (int i = 1; i <= d; ++i)
        cin >> m[i];
    while (q--)
    {
        int k = 1;
        for (int i = 1; i <= d; ++i)
        {
            int l, r;
            cin >> l >> r;
            b[i] = r - l + 1;
            if (b[i] < m[i])
                k = i;
        }
        long long cnt = 1, len = 1;
        for (int i = 1; i < k; ++i)
            cnt *= b[i];
        for (int i = k; i <= d; ++i)
            len *= b[i];
        cout << cnt << ' ' << len << '\n';
    }
}
