#include<bits/stdc++.h>
#include<conio.h>
#include<iomanip>
using namespace std;

int score = 0;
int highscore = 0;

void loadHighScore() {
    ifstream fin("highscore.txt");
    if (fin.is_open()) {
        fin >> highscore;
        fin.close();
    }
}

void saveHighScore() {
    ofstream fout("highscore.txt");
    if (fout.is_open()) {
        fout << highscore;
        fout.close();
    }
}

void upmove(int a[4][4]) {
    int i,j,li,ri;
    for(j=0;j<4;j++) {
        li=0,ri=j;
        for(i=1;i<4;i++) {
            if(a[i][j]!=0) {
                if(a[i-1][j]==0 || a[i-1][j]==a[i][j]) {
                    if(a[li][ri]==a[i][j]) {
                        a[li][ri]*=2;
                        score += a[li][ri];
                        a[i][j]=0;
                    } else {
                        if(a[li][ri]==0) {
                            a[li][ri]=a[i][j];
                            a[i][j]=0;
                        } else {
                            a[++li][ri]=a[i][j];
                            a[i][j]=0;
                        }
                    }
                } else li++;
            }
        }
    }
}

void downmove(int a[4][4]) {
    int i,j,li,ri;
    for(j=0;j<4;j++) {
        li=3,ri=j;
        for(i=2;i>=0;i--) {
            if(a[i][j]!=0) {
                if(a[i+1][j]==0 || a[i+1][j]==a[i][j]) {
                    if(a[li][ri]==a[i][j]) {
                        a[li][ri]*=2;
                        score += a[li][ri];
                        a[i][j]=0;
                    } else {
                        if(a[li][ri]==0) {
                            a[li][ri]=a[i][j];
                            a[i][j]=0;
                        } else {
                            a[--li][ri]=a[i][j];
                            a[i][j]=0;
                        }
                    }
                } else li--;
            }
        }
    }
}

void leftmove(int a[4][4]) {
    int i,j,li,ri;
    for(i=0;i<4;i++) {
        li=i,ri=0;
        for(j=1;j<4;j++) {
            if(a[i][j]!=0) {
                if(a[i][j-1]==0 || a[i][j-1]==a[i][j]) {
                    if(a[li][ri]==a[i][j]) {
                        a[li][ri]*=2;
                        score += a[li][ri];
                        a[i][j]=0;
                    } else {
                        if(a[li][ri]==0) {
                            a[li][ri]=a[i][j];
                            a[i][j]=0;
                        } else {
                            a[li][++ri]=a[i][j];
                            a[i][j]=0;
                        }
                    }
                } else ri++;
            }
        }
    }
}

void rightmove(int a[4][4]) {
    int i,j,li,ri;
    for(i=0;i<4;i++) {
        li=i,ri=3;
        for(j=2;j>=0;j--) {
            if(a[i][j]!=0) {
                if(a[i][j+1]==0 || a[i][j+1]==a[i][j]) {
                    if(a[li][ri]==a[i][j]) {
                        a[li][ri]*=2;
                        score += a[li][ri];
                        a[i][j]=0;
                    } else {
                        if(a[li][ri]==0) {
                            a[li][ri]=a[i][j];
                            a[i][j]=0;
                        } else {
                            a[li][--ri]=a[i][j];
                            a[i][j]=0;
                        }
                    }
                } else ri--;
            }
        }
    }
}


void addblock(int a[4][4]) {
    vector<pair<int,int>> emptyCells;
    for (int i=0; i<4; i++) {
        for (int j=0; j<4; j++) {
            if (a[i][j] == 0) {
                emptyCells.push_back({i,j});
            }
        }
    }
    if (emptyCells.empty()) return;

    int idx = rand() % emptyCells.size();
    int li = emptyCells[idx].first;
    int ri = emptyCells[idx].second;

    int value = (rand() % 10 == 0) ? 4 : 2; // 10% is 4
    a[li][ri] = value;
}

void disp(int a[4][4]) {
    cout<<"\n\t\tPress ESC to quit the game";
    cout<<"\n\t\tScore: "<<score<<"   High Score: "<<highscore;
    cout<<"\n\n\n\n";
    int i,j;
    for(i=0;i<4;i++) {
        cout<<"\t\t\t\t---------------------\n\t\t\t\t";
        for(j=0;j<4;j++) {
            if(a[i][j]==0) cout<<"|"<<setw(4)<<" ";
            else           cout<<"|"<<setw(4)<<a[i][j];
        }
        cout<<"|"<<endl;
    }
    cout<<"\t\t\t\t---------------------\n";
}

int check(int tmp[4][4],int a[4][4]) {
    int fl=1,i,j;
    for(i=0;i<4;i++)
        for(j=0;j<4;j++)
            if(tmp[i][j]!=a[i][j]) {
                fl=0;
                break;
            }
    return fl;
}

int checkover(int a[4][4]) {
    int fl=0,gl=0,i,j;
    for(i=0;i<4;i++)
        for(j=0;j<4;j++)
            if(a[i][j]==0) {
                fl=1;
                break;
            }

    for(i=0;i<3;i++)
        for(j=0;j<3;j++)
            if(a[i+1][j]==a[i][j] || a[i][j+1]==a[i][j]) {
                gl=1;
                break;
            }

    if(fl || gl) return 1;
    else return 0;
}

int main() {
    srand(time(0));
    loadHighScore();
    cout<<"\n\n\n\n\t\t\t2048 GAME\n\n\n\t\tPress any key to continue";
    getch();
    system("cls");

    int a[4][4]={0},tmp[4][4]={0};
    
    int i1=rand()%4, i2=rand()%4;
    int i3,i4;
    while(1) {
        i3=rand()%4; i4=rand()%4;
        if(i3!=i1 || i4!=i2) break;
    }
    a[i1][i2]=2;
    a[i3][i4]=2;

    disp(a);

    int ch;
    while (1) {
        for(int i=0;i<4;i++)
            for(int j=0;j<4;j++)
                tmp[i][j]=a[i][j];

        ch=getch();
        system("cls");
        if(ch==72) upmove(a);
        if(ch==80) downmove(a);
        if(ch==75) leftmove(a);
        if(ch==77) rightmove(a);
        if(ch==27) break;

        if(!check(tmp,a))
            addblock(a);
        disp(a);

        if(!checkover(a)) {
            cout<<"\n\n\t\t\tGAME OVER!!\n\n\n";
            if(score > highscore) {
                cout<<"\t\t\tNew High Score!\n";
                highscore = score;
                saveHighScore();
            }
            getch();
            break;
        }
    }
    return 0;
}

