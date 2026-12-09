% Connessione via USB (sostituisci 'COM3' con la tua porta)
clear all
a = arduino('COM7', 'Nano33IoT');

% Oppure connessione via Wi-Fi (se configurata con arduinosetup)

%a = arduino('192.168.1.50', 'Nano33IoT');

R1 = 330000;  % 330 kOhm
R2 = 1200000; % 1.2 MOhm

for k = 1:30
    % Legge la tensione sul pin A0 (max 3.3V)
    vPin = readVoltage(a, 'A0');
    
    % Calcola la tensione reale della batteria
    vBatteria = vPin * ((R1 + R2) / R2);
    
    % Stima percentuale per cella LiPo (3.2V = 0%, 4.2V = 100%)
    percentuale = ((vBatteria - 3.2) / (4.2 - 3.2)) * 100;
    percentuale = max(0, min(100, percentuale)); % Limita tra 0% e 100%
    
    fprintf('Tensione: %.2f V | Carica: %.0f%%\n', vBatteria, percentuale);
    pause(1);
end

clear a % Libera la connessione a fine lettura
