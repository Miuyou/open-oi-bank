#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    vector<int> p(n + 1);
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    int parity = 0;
    for (int step = 1; step <= 3; ++step)
    {
        int i = n - 1;
        while (i && p[i] > p[i + 1])
            --i;
        if (!i)
            break;
        int j = n;
        while (p[j] < p[i])
            --j;
        swap(p[i], p[j]);
        reverse(p.begin() + i + 1, p.end());
        parity ^= (1 + (n - i) / 2) % 2;
        if (!parity)
        {
            for (int t = 1; t <= n; ++t)
                cout << p[t] << (t == n ? '\n' : ' ');
            return 0;
        }
    }
    cout << -1 << "\n";
}
