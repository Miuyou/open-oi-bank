#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    int k;
    cin >> n >> k;
    vector<long long> a;
    for (long long i = 2; i * i <= n && k > 1; ++i)
        while (n % i == 0 && k > 1)
        {
            a.push_back(i);
            n /= i;
            k--;
        }
    if (k > 1 || n == 1)
    {
        puts("-1");
        return 0;
    }
    for (long long x : a)
        cout << x << " ";
    cout << n;
}
