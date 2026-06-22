#include "ExplorerCommand.h"
#include <shlwapi.h>

// {28B9EBB3-C26E-427F-BC74-0945732F177E}
static const GUID CLSID_ExplorerCommand = { 0x28b9ebb3, 0xc26e, 0x427f, { 0xbc, 0x74, 0x9, 0x45, 0x73, 0x2f, 0x17, 0x7e } };

IFACEMETHODIMP ExplorerCommand::GetTitle(IShellItemArray*, LPWSTR* ppszName)
{
    return SHStrDupW(L"My Context Menu Item", ppszName);
}

IFACEMETHODIMP ExplorerCommand::GetIcon(IShellItemArray*, LPWSTR* ppszIcon)
{
    *ppszIcon = nullptr;
    return E_NOTIMPL; // or SHStrDupW(L"shell32.dll,-16", ppszIcon);
}

IFACEMETHODIMP ExplorerCommand::GetToolTip(IShellItemArray*, LPWSTR* ppszInfotip)
{
    *ppszInfotip = nullptr;
    return E_NOTIMPL;
}

IFACEMETHODIMP ExplorerCommand::GetCanonicalName(GUID* pguidCommandName)
{
    *pguidCommandName = CLSID_ExplorerCommand;
    return S_OK;
}

IFACEMETHODIMP ExplorerCommand::GetState(IShellItemArray*, BOOL, EXPCMDSTATE* pCmdState)
{
    *pCmdState = ECS_ENABLED;
    return S_OK;
}

IFACEMETHODIMP ExplorerCommand::Invoke(IShellItemArray* psiItemArray, IBindCtx*)
{
    // Do your work here. Example: get path of first selected file.
    ComPtr<IShellItem> item;
    if (psiItemArray && SUCCEEDED(psiItemArray->GetItemAt(0, &item)))
    {
        LPWSTR path = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)))
        {
            MessageBoxW(nullptr, path, L"Selected File", MB_OK);
            CoTaskMemFree(path);
        }
    }
    return S_OK;
}

IFACEMETHODIMP ExplorerCommand::GetFlags(EXPCMDFLAGS* pFlags)
{
    *pFlags = ECF_DEFAULT;
    return S_OK;
}

IFACEMETHODIMP ExplorerCommand::EnumSubCommands(IEnumExplorerCommand** ppEnum)
{
    *ppEnum = nullptr;
    return E_NOTIMPL;
}

IFACEMETHODIMP ExplorerCommand::SetSelection(IShellItemArray* psia)
{
    m_psia = psia;
    return S_OK;
}

IFACEMETHODIMP ExplorerCommand::GetSelection(REFIID riid, void** ppv)
{
    return m_psia ? m_psia.CopyTo(riid, ppv) : E_FAIL;
}