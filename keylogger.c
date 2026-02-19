#include <stdio.h>
#include <windows.h>

HHOOK hook;
int count = 0;
LRESULT CALLBACK keyboardProc(int nCode, WPARAM wParam , LPARAM lParam){
   if(nCode == HC_ACTION && wParam == WM_KEYUP){
      KBDLLHOOKSTRUCT *keybdInput = (KBDLLHOOKSTRUCT*) lParam;
      BYTE keybdState[256];
      GetKeyboardState(keybdState);
      WCHAR outPutBuffer[256];

      int res = ToUnicode(
         keybdInput->vkCode,
         keybdInput->scanCode,
         keybdState,
         outPutBuffer,
         256,
         0
      );
      if(res > 0){
         outPutBuffer[res] = L'\0';
         wprintf(L"Key pressed: %ls\n",outPutBuffer);
      }
   }
   return CallNextHookEx(NULL , nCode , wParam , lParam);
}
int main(){
   hook = SetWindowsHookEx(
      WH_KEYBOARD_LL, 
      keyboardProc,
      GetModuleHandle(NULL),
      0
   );

   if(!hook){
      printf("Hook falied\n");
      return 1;
   }

   MSG msg;
   while(GetMessage(&msg ,NULL ,0 ,0 )){
      TranslateMessage(&msg);
      DispatchMessage(&msg);
   }
   UnhookWindowsHookEx(hook);
   return 0;
}
