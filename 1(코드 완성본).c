#include <stdio.h>
#include <stdlib.h>
//코드 제출 전에 주석 다 지우기!!
int N;
char S[30];
int ans_len[1 << 13]; //부분집합의 원소의 개수  
char ans[1 << 13][13]; //각각의 부분집합 모두 모아놓은 배열 
//ex) ans[r][i] -> r번째 부분집합의 i번째 원소

int Compare(const void* a, const void* b) {
    int ra = *(int*)a;  // a를 int 포인터로 변환 후 값 가져오기
    int rb = *(int*)b;
    for (int i = 0; i < N; i++) {
        if (ans[ra][i] != ans[rb][i]) {
            return ans[ra][i] - ans[rb][i];
        }

    }
    return 0;
}

void PowerSet(int n, const char* s, int idx, int num, int r) {
    //n:집합의 원소 크기 s:원소들이 담긴 배열 idx:몇번째 원소를 포함할지 말지 (재귀마다 증가)
    // r:부분집합의 번호(ans의 몇번째 행인지) num: 지금까지 고른 원소 개수(ans_len에 저장하기 위해)
    //재귀 이용-->각 원소마다 포함하냐 안 포함하냐로 구분
    //ans[][]와 anslen의 값들을 다 입력해야됨
    //base case
    if (idx == n) {
        ans_len[r] = num;
        return;
    }
    //recursive case
    //s[idx] 미포함하는 경우
    PowerSet(n, s, idx+1, num, r);

    //s[idx] 포함하는 경우
    int nr = r + (1 << idx);//새로운 부분집합 번호 계산
    for (int i = 0; i < num; i++) {
        ans[nr][i] = ans[r][i];
        //r번째 행에 있던 원소들을 nr번째 행으로 복사
    }
    ans[nr][num] = s[idx];
    PowerSet(n, s, idx+1, num+1, nr);
   
}

int main(void) {

    scanf("%d", &N); //집합의 크기
    for (int i = 0; i < N; i++) scanf(" %c", &S[i]);

    PowerSet(N, S, 0, 0, 0);

    for (int num = 0; num <= N; num++) {
        // 1. 같은 num인 r값들 모으기
        int r_of_samesize[1 << 13];
        int cnt = 0;
        for (int r = 0; r < (1 << N); r++) {
            if (ans_len[r] == num) {
                r_of_samesize[cnt] = r;
                cnt++;
            }
        }

        // 2. qsort로 정렬
        qsort(r_of_samesize, cnt, sizeof(int), Compare);

        // 3. 정렬된 순서대로 출력
        for (int j = 0; j < cnt; j++) {
            int r = r_of_samesize[j];
            printf("{");
            for (int i = 0; i < num; i++) {
                printf("%c", ans[r][i]);
                if (i != num - 1) printf(" ");
            }
            printf("}\n");
        }
    }

    return 0;
}
