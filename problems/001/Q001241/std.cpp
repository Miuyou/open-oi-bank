#include <bits/stdc++.h>
using namespace std;
int main()
{
    string a, b;
    getline(cin, a);
    getline(cin, b);
    int ans = -1, pos = 0;
    for (int i = 0; i < (int)a.size(); ++i)
    {
        int d = abs(a[i] - b[i]);
        if (d > ans)
        {
            ans = d;
            pos = i + 1;
        }
    }
    cout << pos << " " << ans;
}
