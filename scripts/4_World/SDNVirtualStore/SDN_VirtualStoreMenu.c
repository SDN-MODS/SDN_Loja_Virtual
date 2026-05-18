class SDN_VirtualStoreMenu
{
    protected Widget m_Root;
    protected ButtonWidget m_BtnBuy;
    protected ButtonWidget m_BtnClose;
    protected TextWidget m_TxtBalance;

    void SDN_VirtualStoreMenu()
    {
    }

    void ~SDN_VirtualStoreMenu()
    {
        Close();
    }

    void Open(int balance)
    {
        if (m_Root)
            return;

        m_Root = GetGame().GetWorkspace().CreateWidgets("ui/layouts/sdn_virtual_store.layout");
        if (!m_Root)
            return;

        m_BtnBuy = ButtonWidget.Cast(m_Root.FindAnyWidget("BuyButton"));
        m_BtnClose = ButtonWidget.Cast(m_Root.FindAnyWidget("CloseButton"));
        m_TxtBalance = TextWidget.Cast(m_Root.FindAnyWidget("BalanceValue"));

        if (m_TxtBalance)
            m_TxtBalance.SetText(balance.ToString());

        GetGame().GetUIManager().ShowCursor(true);
        GetGame().GetInput().ChangeGameFocus(1);
    }

    void Close()
    {
        if (m_Root)
        {
            m_Root.Unlink();
            m_Root = null;
        }

        GetGame().GetUIManager().ShowCursor(false);
        GetGame().GetInput().ResetGameFocus();
    }

    bool OnClick(Widget w, int x, int y, int button)
    {
        if (!w)
            return false;

        if (w == m_BtnClose)
        {
            Close();
            return true;
        }

        if (w == m_BtnBuy)
        {
            RequestPurchase("PlateCarrierVest", 2500);
            return true;
        }

        return false;
    }

    protected void RequestPurchase(string itemType, int price)
    {
        // TODO: enviar RPC ao servidor com item + preço e validar tudo server-side.
        Print(string.Format("[SDN Store] Purchase requested: %1 (%2)", itemType, price));
    }
}
