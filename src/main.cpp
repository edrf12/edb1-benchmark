#include <algorithm>
#include <chrono>
#include <cmath>
#include <iostream>
#include <random>
#include <sciplot/sciplot.hpp>
#include <vector>

#include "algo/algo.hpp"

using namespace sciplot;
using clk = std::chrono::steady_clock;

// O compilador não pode otimizar a chamada da busca sequencial
template <typename T>
__attribute__((noinline)) void do_not_optimise(const T &val) {
  asm volatile("" : : "g"(&val) : "memory");
}

// gerar os dados aleatoriamente
std::vector<int> gerar_aleatorio(int n, std::mt19937 &gen) {
  std::vector<int> v(n);
  std::uniform_int_distribution<> dis(1, 1000000);
  for (int i = 0; i < n; ++i)
    v[i] = dis(gen);
  return v;
}

// mediana_us(op, n):
// chama op(i) para i em [0, n)
// temporiza cada chamada
// retorna a duração mediana
template <typename Op> double mediana_us(Op op, int n) {
  std::vector<double> amostras;
  amostras.resize(static_cast<size_t>(n));

  auto t1 = clk::now();
  for (int i = 0; i < n; i++) {
    op(i);
  }
  auto t2 = clk::now();
  return std::chrono::duration<double, std::micro>(t2 - t1).count();
}

void plotar_big_o(Plot2D &plot, const std::vector<int> &xs,
                  const std::vector<double> &medido) {
  if (xs.empty() || medido.empty())
    return;

  const double x_ref = xs.front();
  const double y_ref = medido.front();

  const double ref_logn = std::log2(x_ref);
  const double ref_n = x_ref;
  const double ref_nlogn = x_ref * std::log2(x_ref);
  const double ref_n2 = x_ref * x_ref;

  std::vector<double> y_logn, y_n, y_nlogn, y_n2;
  y_logn.reserve(xs.size());
  y_n.reserve(xs.size());
  y_nlogn.reserve(xs.size());
  y_n2.reserve(xs.size());

  for (int xi : xs) {
    double x = static_cast<double>(xi);
    y_logn.push_back(y_ref * (std::log2(x) / ref_logn));
    y_n.push_back(y_ref * (x / ref_n));
    y_nlogn.push_back(y_ref * ((x * std::log2(x)) / ref_nlogn));
    y_n2.push_back(y_ref * ((x * x) / ref_n2));
  }

  // Desenhar as funções
  plot.drawCurve(xs, y_logn).label("O(log n)").lineWidth(1).dashType(5);
  plot.drawCurve(xs, y_n).label("O(n)").lineWidth(1).dashType(5);
  plot.drawCurve(xs, y_nlogn).label("O(n log n)").lineWidth(1).dashType(5);
  plot.drawCurve(xs, y_n2).label("O(n²)").lineWidth(1).dashType(5);
}

int main() {
  std::vector<double> res_ins, res_qui, res_seq, res_bin;

  const int amostras_ord = 100;
  const int amostras_busca = 20000;

  std::vector<int> tamanhos = {100,  500,  1000, 2000, 3000,
                               4000, 5000, 8000, 10000};
  // std::vector<int> tamanhos = {10, 20, 30, 40, 50};

  std::random_device rd;
  std::mt19937 gen(rd());

  for (int n : tamanhos) {
    std::cout << "Processando N = " << n << "..." << std::flush;

    auto original = gerar_aleatorio(n, gen);
    auto ordenado = original;
    std::sort(ordenado.begin(), ordenado.end());

    // --- Ordenacao ---
    double t_ins = mediana_us(
        [&](int) {
          auto c = original;
          ord::insertion(c);
          do_not_optimise(c);
        },
        amostras_ord);
    res_ins.push_back(t_ins);

    double t_qui = mediana_us(
        [&](int) {
          auto c = original;
          ord::quick(c);
          do_not_optimise(c);
        },
        amostras_ord);
    res_qui.push_back(t_qui);

    // --- Busca ---
    std::uniform_int_distribution<> dis_target(1, 1000000);
    std::vector<int> alvos(amostras_busca);

    int idx = 0;
    std::generate(alvos.begin(), alvos.end(), [&] {
      int r = idx++;
      return (r % 2 == 0) ? original[gen() % n] : dis_target(gen);
    });

    double t_seq = mediana_us(
        [&](int i) {
          auto res = busca::sequencial(ordenado, alvos[i]);
          do_not_optimise(res);
        },
        amostras_busca);
    res_seq.push_back(t_seq);

    double t_bin = mediana_us(
        [&](int i) {
          auto res = busca::binaria(ordenado, alvos[i]);
          do_not_optimise(res);
        },
        amostras_busca);
    res_bin.push_back(t_bin);

    std::cout << " Done."
              << "  ins=" << t_ins << " us"
              << "  qui=" << t_qui << " us"
              << "  seq=" << t_seq << " us"
              << "  bin=" << t_bin << " us" << std::endl;
  }

  // Gráfico ordenação
  Plot2D p1;
  p1.xlabel("N");
  p1.ylabel("Tempo (us)");
  p1.xtics().logscale();
  p1.ytics().logscale();
  p1.legend().atOutsideBottom().displayHorizontal().displayExpandWidthBy(2);
  p1.grid().show();

  // Gráfico busca
  Plot2D p2;
  p2.xlabel("N");
  p2.ylabel("Tempo (us)");
  p2.xtics().logscale();
  p2.ytics().logscale();
  p2.legend().atOutsideBottom().displayHorizontal().displayExpandWidthBy(2);
  p2.grid().show();

  // Insertion
  p1.drawCurve(tamanhos, res_ins)
      .label("Insertion (Medido)")
      .lineColor("red")
      .lineWidth(4);

  // Quick
  p1.drawCurve(tamanhos, res_qui)
      .label("Quick (Medido)")
      .lineColor("blue")
      .lineWidth(4);

  // Sequencial
  p2.drawCurve(tamanhos, res_seq)
      .label("Seq (Medido)")
      .lineColor("green")
      .lineWidth(4);

  // Binária
  p2.drawCurve(tamanhos, res_bin)
      .label("Bin (Medido)")
      .lineColor("purple")
      .lineWidth(4);

  // O()
  plotar_big_o(p1, tamanhos, res_ins);
  plotar_big_o(p2, tamanhos, res_seq);

  Figure fig = {{p1, p2}};
  Canvas canvas = {{fig}};
  canvas.size(1280, 720);
  canvas.show();

  return 0;
}
