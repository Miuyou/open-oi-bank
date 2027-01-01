#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    long long H, b = 0, sum = 0;
    cin >> q >> H;
    multiset<long long> s;
    while (q--)
    {
        char op;
        long long x;
        cin >> op >> x;
        int cnt = 0;
        if (op == 'A')
        {
            s.insert(x - b);
            sum += x;
        }
        else
        {
            b += x;
            sum += (long long)s.size() * x;
            while (!s.empty() && *s.begin() + b < 0)
            {
                sum -= *s.begin() + b;
                s.erase(s.begin());
                ++cnt;
            }
            while (!s.empty() && *s.rbegin() + b > H)
            {
                sum -= *s.rbegin() + b;
                s.erase(prev(s.end()));
                ++cnt;
            }
        }
        cout << cnt << " " << sum << "\n";
    }
}
