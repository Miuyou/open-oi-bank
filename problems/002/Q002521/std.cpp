#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    string s;
    cin >> n >> s;
    for (int l = 1; l <= n;)
    {
        int r = l;
        while (r < n && s[r - 1] == '>')
            r++;
        for (int i = r; i >= l; --i)
        {
            if (i != r || l != 1)
                cout << " ";
            cout << i;
        }
        l = r + 1;
    }
}
