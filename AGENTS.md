# Diretrizes do projeto

- Separar planejado, compilado, validado em CI e validado no hardware.
- Usar GitFlow, Conventional Commits e PRs destinados a develop. Sem merge, release, ou mudança de visibilidade sem autorização.
- Fixar ESP-IDF e dependências diretas. Registrar lockfile, versão, hashes, logs, SHA do commit e artefatos. Não declarar repetibilidade integral antes de verificar as dependências transitivas.
- Não publicar MAC, serial, segredos, dados pessoais ou logs identificáveis.
- Não gravar Flash nem conectar periférico remotamente. A execução física é feita pelo proprietário.
- Primeiro validar inicialização UART sem joystick; depois alimentação VBUS segura, enumeração GIP e botões/eixos. Sem rumble no primeiro firmware.
- Repositório público: manter somente código e evidências não sensíveis.
