# Guia Profissional — Loja Virtual DayZ (Enfusion Workbench)

Este pacote entrega:
- `ui/layouts/sdn_virtual_store.layout` (layout da interface).
- Texturas separadas em `ui/textures/*.svg`.

> **Importante:** o jogo/render de UI do DayZ usa texturas em formato `.edds` para melhor compatibilidade/performance. Os arquivos `.svg` foram entregues como **fontes editáveis** para você customizar e exportar.

## 1) Preparar as texturas para o jogo

1. Abra os arquivos `ui/textures/*.svg` no seu editor (Figma, Inkscape, Illustrator).
2. Exporte cada textura para PNG (potências de 2 recomendadas: 256, 512, 1024).
3. No **Enfusion Workbench / DayZ Tools**, converta cada PNG para `.edds` mantendo o mesmo nome:
   - `store_bg_panel.edds`
   - `store_btn_primary.edds`
   - `store_btn_secondary.edds`
   - `store_card_item.edds`
   - `store_icon_coin.edds`
4. Copie os `.edds` para `ui/textures/` no mod.

## 2) Aplicar o .layout

1. Mantenha o arquivo `ui/layouts/sdn_virtual_store.layout` no mod.
2. Verifique se os caminhos das imagens no `.layout` batem com os `.edds` finais.
3. No script da UI, chame:

```c
Widget m_Root;

void ShowStoreUI(PlayerBase player)
{
    if (!m_Root)
    {
        m_Root = GetGame().GetWorkspace().CreateWidgets("ui/layouts/sdn_virtual_store.layout");
    }

    GetGame().GetUIManager().ShowCursor(true);
    GetGame().GetInput().ChangeGameFocus(1);
}

void HideStoreUI()
{
    if (m_Root)
    {
        m_Root.Unlink();
        m_Root = null;
    }

    GetGame().GetUIManager().ShowCursor(false);
    GetGame().GetInput().ResetGameFocus();
}
```

## 3) Boas práticas Enforce Script (produção)

- Separe em camadas:
  - **UI Controller** (abrir/fechar, eventos de botão).
  - **Store Service** (validação de saldo, preço, stock).
  - **RPC Layer** (cliente solicita compra, servidor autoriza e entrega item).
- Nunca finalize compra somente no client.
- No servidor, valide:
  - moeda do jogador,
  - disponibilidade do item,
  - anti-spam/anti-duplicação.

## 4) Checklist de integração

- [ ] Todas as texturas convertidas para `.edds`.
- [ ] Caminhos do `.layout` válidos.
- [ ] UI abre com atalho/NPC/interação.
- [ ] Botões conectados em `OnClick`.
- [ ] Compra validada via servidor.
- [ ] Logs de erro limpos no Script Console.

## 5) Próximos passos sugeridos

- Adicionar paginação real do grid de produtos.
- Popular catálogo via JSON de configuração (economia dinâmica).
- Integrar permissões/tiers VIP para descontos.
