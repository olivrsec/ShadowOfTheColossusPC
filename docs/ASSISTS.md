# Trapaças: vida, resistência e teletransporte

Tudo começa desligado e só funciona na edição USA (SCUS-97472) no PC.

## Durante o jogo

Abra **F1 → Trapaças**.

- **Vida infinita:** os golpes não tiram vida de Wander. Algumas mortes ainda
  podem acontecer, como as que o jogo força em certas cenas.
- **Resistência infinita:** Wander não se cansa ao se segurar.
- **Ir ao colosso:** escolha um dos 16 com esquerda e direita e confirme duas
  vezes. Ele vira o seu próximo colosso, mesmo que você já o tenha derrotado.
- **Ir ao santuário:** leva ao templo ou a um dos outros 24 santuários. O nome é o
  quadrado dele no mapa do jogo.

Vida e resistência valem até você fechar o jogo. Antes de um teletransporte, o jogo
salva automaticamente. Para voltar, carregue esse salvamento em **F1 → Estados**.
O cartão de memória só muda quando você salva num santuário.

Depois que você usa uma trapaça, as conquistas daquela sessão ficam marcadas como
assistidas.

## Pelo launcher

Em **Configurações**, você pode deixar vida ou resistência ligadas desde o início do
jogo. Ao abrir o executável direto, use `SOTC_INFINITE_HEALTH=1` ou
`SOTC_INFINITE_GRIP=1`.

## Como funciona

A proteção age nas rotinas do jogo que tiram vida ou resistência e mantém o valor atual
da barra. Recuperar vida, ganhar barra com itens, animações de impacto e quedas
continuam por conta do jogo. As mudanças de vida do final da história também. Se a
vida já estiver em zero, Wander morre normalmente.
