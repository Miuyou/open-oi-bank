#include <bits/stdc++.h>
using namespace std;
string s;
int pos;
bool take()
{
    return s[pos++] == '1';
}
int main()
{
    int n;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
    {
        bool ans = (take() && take()) || take();
        cout << ans;
    }
    cout << '\n'
         << pos;
}
