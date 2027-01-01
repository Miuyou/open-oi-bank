#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    char x = 'A', y = 'C', z = 'B';
    long long ans = 0;
    for (int i = (int)s.size() - 1; i >= 0; --i)
    {
        if (s[i] == x)
            swap(y, z);
        else if (s[i] == y)
        {
            ans += 1LL << i;
            swap(x, z);
        }
        else
        {
            cout << -1;
            return 0;
        }
    }
    cout << ans;
}
