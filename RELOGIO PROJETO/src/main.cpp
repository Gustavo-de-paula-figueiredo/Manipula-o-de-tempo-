#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <LiquidCrystal_I2C.h>
#include <ezTime.h>
#include <Bounce2.h>

//? REDE PARA SE CONECTAR
const char *SSID = "SALA 09";   //* Nome da rede
const char *SENHA = "info@134"; //*Senha da rede

//? CONSTANTE DE TEMPO
const unsigned long tempodeconexao = 15000;
const unsigned long tempodereconexao = 5000;

//?INSTANCIAS DE OBJETOS
WiFiUDP ntpUDP;
LiquidCrystal_I2C lcd(0x27, 20, 4);
Timezone tempo;
Bounce Botao1 = Bounce();
#define pinbotao1 0
//? PROTOTIPAR FUNÇÕES
void conectaWiFi(void);
void ReconectarWiFi(void);

bool tipoDehoras = 0;

void setup()
{
  Serial.begin(9600);
  conectaWiFi();
  tempo.setLocation(F("America/Sao_Paulo"));
  lcd.init();
  lcd.backlight();
  Botao1.attach(pinbotao1, INPUT_PULLUP);
  waitForSync();
}

void loop()
{
  Botao1.update();
  ReconectarWiFi();

  lcd.setCursor(0, 1);
  lcd.print("HORA: ");
  if (Botao1.fell())
  {
    tipoDehoras = !tipoDehoras;
  }

  lcd.setCursor(0, 2);
  lcd.print("DIA:");
  lcd.print(tempo.day());

  if (tipoDehoras == false)
  {

    lcd.setCursor(6, 1);
    lcd.print(tempo.hour());
    lcd.print(":");
    lcd.setCursor(9, 1);
    lcd.print(tempo.minute());
    lcd.print(":");
    lcd.setCursor(12, 1);
    lcd.print(tempo.second());
  }
  else
  {
    lcd.setCursor(6, 1);
    lcd.print("0");
    lcd.print(tempo.hourFormat12());
    lcd.print(":");
    lcd.setCursor(9, 1);
    lcd.print(tempo.minute());
    lcd.print(":");
    lcd.setCursor(12, 1);
    lcd.print(tempo.second());
  }

  lcd.setCursor(0, 3);
  switch (tempo.weekday())
  {
  case 1:
    lcd.print("Domingo");
    break;

  case 2:
    lcd.print("Segunda");
    break;

  case 3:
    lcd.print("Terça");
    break;

  case 4:
    lcd.print("Quarta");
    break;

  case 5:
    lcd.print("Quinta");
    break;

  case 6:
    lcd.print("Sexta");
    break;

  case 7:
    lcd.print("Sabado");
    break;
  }

  lcd.setCursor(0, 0);
  lcd.print("ANO:");
  lcd.print(tempo.year());

  lcd.setCursor(9, 0);
  lcd.print("MES:");
  switch (tempo.month())
  {
  case 1:
    lcd.print("Janeiro");
    break;

  case 2:
    lcd.print("Feveiro");
    break;

  case 3:
    lcd.print("Marco");
    break;

  case 4:
    lcd.print("Abril");
    break;

  case 5:
    lcd.print("Maio");
    break;

  case 6:
    lcd.print("junho");
    break;

  case 7:
    lcd.print("julho");
    break;

  case 8:
    lcd.print("Agosto");
    break;

  case 9:
    lcd.print("Setembro");
    break;

  case 10:
    lcd.print("Outubro");
    break;

  case 11:
    lcd.print("Novembro");
    break;

  case 12:
    lcd.print("Dezembro");
    break;
  }

  //  delay(1000);
}

void conectaWiFi()
{

  Serial.printf("CONECTANDO AO WIFI: %s", SSID);

  WiFi.begin(SSID, SENHA); //* INICIA O WIFI E SE CONECTA A REDE

  unsigned long tempoInicialWiFi = millis();

  while (WiFi.status() != WL_CONNECTED && millis() - tempoInicialWiFi < tempodeconexao) //* Verifica se o estado do wifi é diferente de conectado
  {
    Serial.print(".");
    delay(500);
  }

  if (WiFi.status() == WL_CONNECTED) //* verifica se o estado do wifi é igual conectado
  {
    Serial.println("\n WiFi conectado com sucesso!");
    Serial.print("ENDEREÇO IP:");
    Serial.println(WiFi.localIP());
  }
  else
  {
    Serial.println("\nERROA AO CONECTAR NO WIFI verifique a senha e a rede");
  }
}
void ReconectarWiFi()
{
  unsigned long tempoAtual = millis();
  static unsigned long tempoDaUltimaConexao = 0;

  if (tempoAtual - tempoDaUltimaConexao > tempodereconexao)
  {
    if (WiFi.status() != WL_CONNECTED)
    {
      Serial.println("\n Conexao Perdida! Tentando reconectar...");
      conectaWiFi();
    }
    tempoDaUltimaConexao = tempoAtual;
  }
}