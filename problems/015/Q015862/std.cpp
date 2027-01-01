#include <bits/stdc++.h>
using namespace std;
const int N = 1000010, mod = 1000000007;
bool seen[N];
int main()
{
    int n;
    string s;
    cin >> n >> s;
    int cnt = 0, ways = 1;
    for (int i = 1; i <= n; ++i)
    {
        if (s[i - 1] == '0')
            continue;
        if (seen[i])
            ways = ways * 2 % mod;
        else
            ++cnt;
        for (int j = i * 2; j <= n; j += i)
        {
            if (s[j - 1] == '0')
            {
                cout << "-1 0";
                return 0;
            }
            seen[j] = true;
        }
    }
    cout << cnt << " " << ways;
}
