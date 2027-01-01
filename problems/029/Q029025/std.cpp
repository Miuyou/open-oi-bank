#include <bits/stdc++.h>
using namespace std;
int b[1010];
int main()
{
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
        cin >> b[i];
    char s[20];
    for (int i = 1; i <= q; ++i)
    {
        cin >> setw(b[i]) >> s;
        cout << s << '\n';
    }
    string t;
    cin >> t;
    cout << t << '\n';
}
