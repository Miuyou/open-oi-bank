#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, n;
    cin >> a >> b >> n;
    set<long long> f;
    for (long long x = n;; x /= a)
    {
        for (long long y = x;; y /= b)
        {
            f.insert(y);
            if (y % b)
                break;
        }
        if (x % a)
            break;
    }
    cout << f.size() << " " << *f.begin();
}
