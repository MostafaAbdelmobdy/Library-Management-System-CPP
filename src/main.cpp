#define NOMINMAX
#define UNICODE
#define _UNICODE
#include <windows.h>
#include <commctrl.h>
#include <algorithm>
#include <string>
#include <vector>

#include "database/Database.h"
#include "repositories/BookRepository.h"
#include "repositories/MemberRepository.h"
#include "repositories/LoanRepository.h"
#include "services/LibraryService.h"

#pragma comment(lib, "comctl32.lib")

static Database g_db("library_data.txt");
static BookRepository g_bookRepo(g_db);
static MemberRepository g_memberRepo(g_db);
static LoanRepository g_loanRepo(g_db);
static LibraryService g_service(g_bookRepo, g_memberRepo, g_loanRepo);

static HWND g_hList = nullptr;
static HWND g_hTitle = nullptr;
static HWND g_hAuthor = nullptr;
static HWND g_hCategory = nullptr;
static HWND g_hBorrower = nullptr;
static HWND g_hSearch = nullptr;
static HWND g_hStats = nullptr;

static HFONT g_hFont = nullptr;
static HFONT g_hFontBold = nullptr;
static HFONT g_hFontTitle = nullptr;

static HBRUSH g_hBgBrush = nullptr;
static HBRUSH g_hCardBrush = nullptr;
static HBRUSH g_hEditBrush = nullptr;

static const COLORREF CLR_BG     = RGB(24, 24, 37);
static const COLORREF CLR_CARD   = RGB(36, 39, 58);
static const COLORREF CLR_EDIT   = RGB(49, 50, 68);
static const COLORREF CLR_TEXT   = RGB(235, 238, 255);
static const COLORREF CLR_MUTED  = RGB(166, 173, 200);

static const COLORREF CLR_BLUE   = RGB(59, 130, 246);
static const COLORREF CLR_ORANGE = RGB(245, 158, 11);
static const COLORREF CLR_GREEN  = RGB(16, 185, 129);
static const COLORREF CLR_RED    = RGB(239, 68, 68);
static const COLORREF CLR_GRAY   = RGB(75, 85, 99);

enum {
    ID_BTN_ADD    = 101,
    ID_BTN_BORROW = 102,
    ID_BTN_RETURN = 103,
    ID_BTN_DELETE = 104,
    ID_BTN_SEARCH = 105,
    ID_BTN_RESET  = 106
};

static std::wstring getText(HWND hWnd) {
    int len = GetWindowTextLengthW(hWnd);
    std::wstring buf(len + 1, L'\0');
    GetWindowTextW(hWnd, &buf[0], len + 1);
    buf.resize(len);
    return buf;
}

static void refreshList(const std::wstring& filter = L"") {
    ListView_DeleteAllItems(g_hList);
    auto books = g_service.searchBooks(filter);

    int row = 0;
    for (const auto& b : books) {
        std::wstring idStr = std::to_wstring(b.id);
        LVITEMW item{};
        item.mask = LVIF_TEXT | LVIF_PARAM;
        item.iItem = row;
        item.lParam = b.id;
        item.pszText = &idStr[0];
        ListView_InsertItem(g_hList, &item);

        ListView_SetItemText(g_hList, row, 1, const_cast<LPWSTR>(b.title.c_str()));
        ListView_SetItemText(g_hList, row, 2, const_cast<LPWSTR>(b.author.c_str()));
        ListView_SetItemText(g_hList, row, 3, const_cast<LPWSTR>(b.category.c_str()));

        std::wstring st = b.available ? L"Available" : L"Borrowed";
        ListView_SetItemText(g_hList, row, 4, const_cast<LPWSTR>(st.c_str()));

        std::wstring br = b.available ? L"-" : (b.borrower.empty() ? L"Unknown" : b.borrower);
        ListView_SetItemText(g_hList, row, 5, const_cast<LPWSTR>(br.c_str()));
        row++;
    }

    LibraryStats st = g_service.getStats();
    std::wstring stats = L"Total: " + std::to_wstring(st.totalBooks) +
                         L"   |   Available: " + std::to_wstring(st.availableBooks) +
                         L"   |   Borrowed: " + std::to_wstring(st.borrowedBooks);
    SetWindowTextW(g_hStats, stats.c_str());
}

static int getSelectedBookId() {
    int idx = ListView_GetNextItem(g_hList, -1, LVNI_SELECTED);
    if (idx == -1) return -1;
    LVITEMW item{};
    item.iItem = idx;
    item.mask = LVIF_PARAM;
    ListView_GetItem(g_hList, &item);
    return static_cast<int>(item.lParam);
}

static void drawRoundedButton(LPDRAWITEMSTRUCT dis, COLORREF color) {
    HDC hdc = dis->hDC;
    RECT rc = dis->rcItem;
    bool pressed = (dis->itemState & ODS_SELECTED) != 0;

    if (pressed) {
        color = RGB(
            std::max(0, static_cast<int>(GetRValue(color)) - 25),
            std::max(0, static_cast<int>(GetGValue(color)) - 25),
            std::max(0, static_cast<int>(GetBValue(color)) - 25)
        );
    }

    HBRUSH bgBrush = CreateSolidBrush(color);
    HPEN nullPen = CreatePen(PS_NULL, 0, color);
    HGDIOBJ oldBrush = SelectObject(hdc, bgBrush);
    HGDIOBJ oldPen = SelectObject(hdc, nullPen);

    RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, 10, 10);

    wchar_t text[64];
    GetWindowTextW(dis->hwndItem, text, 64);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));
    SelectObject(hdc, g_hFontBold);
    DrawTextW(hdc, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(bgBrush);
    DeleteObject(nullPen);
}

static HWND makeLabel(HWND parent, const wchar_t* text, int x, int y, int w, int h, HFONT font) {
    HWND lbl = CreateWindowW(L"STATIC", text, WS_VISIBLE | WS_CHILD, x, y, w, h, parent, nullptr, nullptr, nullptr);
    SendMessageW(lbl, WM_SETFONT, (WPARAM)font, TRUE);
    return lbl;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        g_hBgBrush   = CreateSolidBrush(CLR_BG);
        g_hCardBrush = CreateSolidBrush(CLR_CARD);
        g_hEditBrush = CreateSolidBrush(CLR_EDIT);

        g_hFont      = CreateFontW(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
        g_hFontBold  = CreateFontW(18, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
        g_hFontTitle = CreateFontW(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");

        makeLabel(hWnd, L"Library Management System", 28, 18, 420, 36, g_hFontTitle);
        g_hStats = makeLabel(hWnd, L"", 480, 28, 420, 24, g_hFontBold);

        g_hSearch = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 28, 70, 580, 32, hWnd, nullptr, nullptr, nullptr);
        SendMessageW(g_hSearch, WM_SETFONT, (WPARAM)g_hFont, TRUE);

        CreateWindowW(L"BUTTON", L"Search",   WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 622, 68, 120, 36, hWnd, (HMENU)ID_BTN_SEARCH, nullptr, nullptr);
        CreateWindowW(L"BUTTON", L"Show All", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 754, 68, 120, 36, hWnd, (HMENU)ID_BTN_RESET,  nullptr, nullptr);

        INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_LISTVIEW_CLASSES};
        InitCommonControlsEx(&icc);

        g_hList = CreateWindowExW(
            0, WC_LISTVIEWW, nullptr,
            WS_VISIBLE | WS_CHILD | LVS_REPORT | LVS_SINGLESEL | LVS_SHOWSELALWAYS | WS_BORDER,
            28, 120, 846, 290, hWnd, nullptr, nullptr, nullptr
        );
        ListView_SetExtendedListViewStyle(g_hList, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
        ListView_SetBkColor(g_hList, CLR_CARD);
        ListView_SetTextBkColor(g_hList, CLR_CARD);
        ListView_SetTextColor(g_hList, CLR_TEXT);
        SendMessageW(g_hList, WM_SETFONT, (WPARAM)g_hFont, TRUE);

        auto addCol = [&](int idx, const wchar_t* name, int width) {
            LVCOLUMNW col{};
            col.mask = LVCF_TEXT | LVCF_WIDTH;
            col.pszText = const_cast<LPWSTR>(name);
            col.cx = width;
            ListView_InsertColumn(g_hList, idx, &col);
        };
        addCol(0, L"ID",       55);
        addCol(1, L"Title",    280);
        addCol(2, L"Author",   190);
        addCol(3, L"Category", 120);
        addCol(4, L"Status",   100);
        addCol(5, L"Borrower", 100);

        makeLabel(hWnd, L"Borrower Name (for Borrow):", 28, 434, 240, 24, g_hFontBold);
        g_hBorrower = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 265, 430, 185, 32, hWnd, nullptr, nullptr, nullptr);
        SendMessageW(g_hBorrower, WM_SETFONT, (WPARAM)g_hFont, TRUE);

        CreateWindowW(L"BUTTON", L"Borrow Book", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 465, 426, 130, 40, hWnd, (HMENU)ID_BTN_BORROW, nullptr, nullptr);
        CreateWindowW(L"BUTTON", L"Return Book", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 605, 426, 130, 40, hWnd, (HMENU)ID_BTN_RETURN, nullptr, nullptr);
        CreateWindowW(L"BUTTON", L"Delete Book", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 745, 426, 129, 40, hWnd, (HMENU)ID_BTN_DELETE, nullptr, nullptr);

        makeLabel(hWnd, L"Title",    28,  488, 120, 22, g_hFontBold);
        makeLabel(hWnd, L"Author",   348, 488, 120, 22, g_hFontBold);
        makeLabel(hWnd, L"Category", 578, 488, 120, 22, g_hFontBold);

        g_hTitle    = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 28,  512, 306, 32, hWnd, nullptr, nullptr, nullptr);
        g_hAuthor   = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 348, 512, 216, 32, hWnd, nullptr, nullptr, nullptr);
        g_hCategory = CreateWindowW(L"EDIT", L"", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 578, 512, 150, 32, hWnd, nullptr, nullptr, nullptr);

        SendMessageW(g_hTitle,    WM_SETFONT, (WPARAM)g_hFont, TRUE);
        SendMessageW(g_hAuthor,   WM_SETFONT, (WPARAM)g_hFont, TRUE);
        SendMessageW(g_hCategory, WM_SETFONT, (WPARAM)g_hFont, TRUE);

        CreateWindowW(L"BUTTON", L"+ Add Book", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW, 742, 509, 132, 38, hWnd, (HMENU)ID_BTN_ADD, nullptr, nullptr);

        refreshList();
        return 0;
    }

    case WM_CTLCOLORSTATIC: {
        HDC hdc = (HDC)wParam;
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, ((HWND)lParam == g_hStats) ? CLR_MUTED : CLR_TEXT);
        return (LRESULT)g_hBgBrush;
    }

    case WM_CTLCOLOREDIT: {
        HDC hdc = (HDC)wParam;
        SetBkColor(hdc, CLR_EDIT);
        SetTextColor(hdc, CLR_TEXT);
        return (LRESULT)g_hEditBrush;
    }

    case WM_DRAWITEM: {
        LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lParam;
        switch (dis->CtlID) {
        case ID_BTN_ADD:    drawRoundedButton(dis, CLR_BLUE);   break;
        case ID_BTN_SEARCH: drawRoundedButton(dis, CLR_BLUE);   break;
        case ID_BTN_RESET:  drawRoundedButton(dis, CLR_GRAY);   break;
        case ID_BTN_BORROW: drawRoundedButton(dis, CLR_ORANGE); break;
        case ID_BTN_RETURN: drawRoundedButton(dis, CLR_GREEN);  break;
        case ID_BTN_DELETE: drawRoundedButton(dis, CLR_RED);    break;
        }
        return TRUE;
    }

    case WM_COMMAND: {
        int id = LOWORD(wParam);
        std::wstring err;
        if (id == ID_BTN_ADD) {
            std::wstring title = getText(g_hTitle);
            std::wstring author = getText(g_hAuthor);
            std::wstring cat = getText(g_hCategory);
            if (title.empty() || author.empty()) {
                MessageBoxW(hWnd, L"Please enter Title and Author.", L"Missing Data", MB_OK | MB_ICONWARNING);
                return 0;
            }
            g_service.addBook(title, author, cat);
            SetWindowTextW(g_hTitle, L"");
            SetWindowTextW(g_hAuthor, L"");
            SetWindowTextW(g_hCategory, L"");
            refreshList(getText(g_hSearch));
        } else if (id == ID_BTN_BORROW) {
            int bookId = getSelectedBookId();
            if (bookId == -1) {
                MessageBoxW(hWnd, L"Select a book from the table first.", L"Info", MB_OK | MB_ICONINFORMATION);
                return 0;
            }
            if (!g_service.borrowBook(bookId, getText(g_hBorrower), err)) {
                MessageBoxW(hWnd, err.c_str(), L"Notice", MB_OK | MB_ICONWARNING);
                return 0;
            }
            SetWindowTextW(g_hBorrower, L"");
            refreshList(getText(g_hSearch));
        } else if (id == ID_BTN_RETURN) {
            int bookId = getSelectedBookId();
            if (bookId == -1) {
                MessageBoxW(hWnd, L"Select a book from the table first.", L"Info", MB_OK | MB_ICONINFORMATION);
                return 0;
            }
            if (!g_service.returnBook(bookId, err)) {
                MessageBoxW(hWnd, err.c_str(), L"Notice", MB_OK | MB_ICONWARNING);
                return 0;
            }
            refreshList(getText(g_hSearch));
        } else if (id == ID_BTN_DELETE) {
            int bookId = getSelectedBookId();
            if (bookId == -1) {
                MessageBoxW(hWnd, L"Select a book to delete.", L"Info", MB_OK | MB_ICONINFORMATION);
                return 0;
            }
            if (MessageBoxW(hWnd, L"Delete the selected book?", L"Confirm Delete", MB_YESNO | MB_ICONQUESTION) == IDYES) {
                if (!g_service.deleteBook(bookId, err)) {
                    MessageBoxW(hWnd, err.c_str(), L"Notice", MB_OK | MB_ICONWARNING);
                    return 0;
                }
                refreshList(getText(g_hSearch));
            }
        } else if (id == ID_BTN_SEARCH) {
            refreshList(getText(g_hSearch));
        } else if (id == ID_BTN_RESET) {
            SetWindowTextW(g_hSearch, L"");
            refreshList();
        }
        return 0;
    }

    case WM_DESTROY:
        DeleteObject(g_hBgBrush);
        DeleteObject(g_hCardBrush);
        DeleteObject(g_hEditBrush);
        DeleteObject(g_hFont);
        DeleteObject(g_hFontBold);
        DeleteObject(g_hFontTitle);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, PWSTR, int nCmdShow) {
    const wchar_t CLASS_NAME[] = L"ModernLibraryGui";

    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(CLR_BG);

    RegisterClassW(&wc);

    HWND hWnd = CreateWindowExW(
        0, CLASS_NAME, L"Library Management System",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 920, 610,
        nullptr, nullptr, hInst, nullptr
    );

    if (!hWnd) return 0;
    ShowWindow(hWnd, nCmdShow);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}
