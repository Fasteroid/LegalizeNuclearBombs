#pragma once
#include <wrl/implements.h>
#include <shobjidl_core.h>

using namespace Microsoft::WRL;

class 
__declspec(uuid("28B9EBB3-C26E-427F-BC74-0945732F177E"))
ExplorerCommand : public RuntimeClass<
    RuntimeClassFlags<ClassicCom>,
    IExplorerCommand,
    IObjectWithSelection
> {
public:
    // IExplorerCommand
    IFACEMETHODIMP GetTitle(IShellItemArray* psiItemArray, LPWSTR* ppszName) override;
    IFACEMETHODIMP GetIcon(IShellItemArray* psiItemArray, LPWSTR* ppszIcon) override;
    IFACEMETHODIMP GetToolTip(IShellItemArray* psiItemArray, LPWSTR* ppszInfotip) override;
    IFACEMETHODIMP GetCanonicalName(GUID* pguidCommandName) override;
    IFACEMETHODIMP GetState(IShellItemArray* psiItemArray, BOOL fOkToBeSlow, EXPCMDSTATE* pCmdState) override;
    IFACEMETHODIMP Invoke(IShellItemArray* psiItemArray, IBindCtx* pbc) override;
    IFACEMETHODIMP GetFlags(EXPCMDFLAGS* pFlags) override;
    IFACEMETHODIMP EnumSubCommands(IEnumExplorerCommand** ppEnum) override;

    // IObjectWithSelection
    IFACEMETHODIMP SetSelection(IShellItemArray* psia) override;
    IFACEMETHODIMP GetSelection(REFIID riid, void** ppv) override;

private:
    ComPtr<IShellItemArray> m_psia;
};