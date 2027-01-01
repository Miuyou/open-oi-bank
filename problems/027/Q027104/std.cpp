#include <bits/stdc++.h>
using namespace std;
priority_queue<long long> L;
priority_queue<long long, vector<long long>, greater<long long>> R;

int main()
{
    int n;
    cin >> n;
    long long c = 0, u = 0, v = 0;
    for (int i = 1, a, l, r; i <= n; ++i)
    {
        cin >> a >> l >> r;
        u += l;
        v += r;
        L.push(a - u);
        R.push(a - v);
        long long p = L.top() + u, q = R.top() + v;
        if (p > q)
        {
            c += p - q;
            L.pop();
            R.pop();
            L.push(q - u);
            R.push(p - v);
        }
        cout << c << " " << L.top() + u << " " << R.top() + v << "\n";
    }
}
