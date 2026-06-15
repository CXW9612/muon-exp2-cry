// truth_reco.cxx — truth vs reco resolution for muon_exp2 5-layer events
// Truth: primary muon step closest to layer XY interface Z
// Reco:  energy-weighted hit position per scintillator sub-layer (X / Y)
// Usage: root -l -q 'truth_reco.cxx("input.root")'
//        root -l -q 'truth_reco.cxx'   (uses default slim file)

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

#include <TFile.h>
#include <TTree.h>
#include <TH1F.h>
#include <TCanvas.h>
#include <TStyle.h>
#include <TF1.h>
#include <TSystem.h>
#include <TLegend.h>

// ── Configuration ──
const int    nLayers         = 5;
const char*  layer_names[5]  = {"L1", "L2", "L4", "L5", "L6"};
const double z_iface[5]      = {10.0, -215.0, -690.0, -965.0, -1190.0};  // mm
const int    scintIdx_map[5] = {1, 2, 3, 4, 5};   // scintIdx for each layer

// ── Branch data holders ──
int nSteps_val;
std::vector<int>    *step_trackID = nullptr;
std::vector<int>    *step_pdg     = nullptr;
std::vector<double> *step_x       = nullptr;
std::vector<double> *step_y       = nullptr;
std::vector<double> *step_z       = nullptr;
std::vector<double> *hit_edep     = nullptr;
std::vector<double> *hit_x        = nullptr;
std::vector<double> *hit_y        = nullptr;
std::vector<int>    *hit_copyNo   = nullptr;
std::vector<int>    *hit_trackID  = nullptr;


void truth_reco(
    TString filename = "/lustre/collider/wuchonghao/muon_exp/simulation/muon_exp_1M_vacuum_slim.root"
) {
    // ── Open file ──
    TFile *f = TFile::Open(filename);
    if (!f || f->IsZombie()) {
        std::cerr << "ERROR: cannot open " << filename << std::endl;
        return;
    }
    TTree *t = (TTree*)f->Get("events");
    if (!t) {
        std::cerr << "ERROR: no tree 'events'" << std::endl;
        f->Close();
        return;
    }

    Long64_t nTotal = t->GetEntries();
    std::cout << "[truth_reco] Input: " << filename << std::endl;
    std::cout << "[truth_reco] Events: " << nTotal << std::endl;

    // ── Set branch addresses ──
    t->SetBranchAddress("nSteps",       &nSteps_val);
    t->SetBranchAddress("step_trackID", &step_trackID);
    t->SetBranchAddress("step_pdg",     &step_pdg);
    t->SetBranchAddress("step_x",       &step_x);
    t->SetBranchAddress("step_y",       &step_y);
    t->SetBranchAddress("step_z",       &step_z);
    t->SetBranchAddress("hit_edep",     &hit_edep);
    t->SetBranchAddress("hit_x",        &hit_x);
    t->SetBranchAddress("hit_y",        &hit_y);
    t->SetBranchAddress("hit_copyNo",   &hit_copyNo);
    t->SetBranchAddress("hit_trackID",  &hit_trackID);

    // ── Histograms ──
    TH1F *h_dx[nLayers], *h_dy[nLayers];
    for (int i = 0; i < nLayers; i++) {
        h_dx[i] = new TH1F(Form("h_dx_%s", layer_names[i]),
                           Form("%s dx = truth_x - reco_x;dx [mm];Events", layer_names[i]),
                           200, -10, 10);
        h_dy[i] = new TH1F(Form("h_dy_%s", layer_names[i]),
                           Form("%s dy = truth_y - reco_y;dy [mm];Events", layer_names[i]),
                           200, -10, 10);
    }
    TH1F *h_dx_all = new TH1F("h_dx_all", "dx = truth_x - reco_x (L1-L6);dx [mm];Events", 200, -10, 10);
    TH1F *h_dy_all = new TH1F("h_dy_all", "dy = truth_y - reco_y (L1-L6);dy [mm];Events", 200, -10, 10);

    // ── Per-layer accumulators ──
    double sum_dx[5] = {0}, sum_dy[5] = {0};
    double sum_dx2[5] = {0}, sum_dy2[5] = {0};
    Long64_t n_pairs[5] = {0};
    // In-range [-10, 10] mm
    double sum_dx_in[5] = {0}, sum_dy_in[5] = {0};
    double sum_dx2_in[5] = {0}, sum_dy2_in[5] = {0};
    Long64_t n_pairs_in[5] = {0};

    // ── Event loop ──
    for (Long64_t ev = 0; ev < nTotal; ev++) {
        t->GetEntry(ev);

        if (ev % 2000 == 0) {
            std::cout << "[truth_reco] processed " << ev << " / " << nTotal << std::endl;
        }

        int nst = nSteps_val;
        if (nst == 0) continue;

        // ── Collect primary muon steps ──
        struct MuStep { double x, y, z; };
        std::vector<MuStep> mu_steps;
        for (int i = 0; i < nst; i++) {
            if ((*step_trackID)[i] == 1 && abs((*step_pdg)[i]) == 13) {
                mu_steps.push_back({(*step_x)[i], (*step_y)[i], (*step_z)[i]});
            }
        }
        if (mu_steps.size() < 2) continue;

        // ── Process each layer ──
        for (int il = 0; il < nLayers; il++) {
            double zf = z_iface[il];
            int sidx = scintIdx_map[il];

            // ── Truth: step closest to z_iface (no interpolation) ──
            double truth_x = 0, truth_y = 0;
            bool found_truth = false;
            double best_dz = 1e9;
            for (const auto &s : mu_steps) {
                double dz = fabs(s.z - zf);
                if (dz < best_dz) {
                    best_dz = dz;
                    truth_x = s.x;
                    truth_y = s.y;
                    found_truth = true;
                }
            }
            if (!found_truth) continue;

            // ── Reco: energy-weighted hit position ──
            double sum_wx = 0, sum_wy = 0;
            double wx = 0, wy = 0;

            int nh = hit_edep->size();
            for (int i = 0; i < nh; i++) {
                int cn = (*hit_copyNo)[i];
                int si = (cn >= 10000) ? cn / 10000 : cn / 1000;
                if (si != sidx) continue;

                double edep = (*hit_edep)[i];
                if (cn >= 10000) {
                    sum_wy += (*hit_y)[i] * edep;
                    wy     += edep;
                } else {
                    sum_wx += (*hit_x)[i] * edep;
                    wx     += edep;
                }
            }

            if (wx > 0 && wy > 0) {
                double reco_x = sum_wx / wx;
                double reco_y = sum_wy / wy;

                double dx = truth_x - reco_x;
                double dy = truth_y - reco_y;

                h_dx[il]->Fill(dx);
                h_dy[il]->Fill(dy);
                h_dx_all->Fill(dx);
                h_dy_all->Fill(dy);

                sum_dx[il]  += dx;   sum_dx2[il] += dx * dx;
                sum_dy[il]  += dy;   sum_dy2[il] += dy * dy;
                n_pairs[il]++;

                if (fabs(dx) <= 10) {
                    sum_dx_in[il]  += dx;   sum_dx2_in[il] += dx * dx;
                    n_pairs_in[il]++;
                }
                if (fabs(dy) <= 10) {
                    sum_dy_in[il]  += dy;   sum_dy2_in[il] += dy * dy;
                }
            }
        }
    }

    std::cout << "\n[truth_reco] === Summary (full range) ===" << std::endl;
    std::cout << " Layer |  Pairs  |  dx_mean  dx_rms  |  dy_mean  dy_rms" << std::endl;
    std::cout << "-------|---------|-------------------|-------------------" << std::endl;
    for (int i = 0; i < nLayers; i++) {
        if (n_pairs[i] == 0) {
            std::cout << Form("  %-4s | %7lld |       --        |       --",
                              layer_names[i], n_pairs[i]) << std::endl;
            continue;
        }
        double mean_dx = sum_dx[i] / n_pairs[i];
        double mean_dy = sum_dy[i] / n_pairs[i];
        double rms_dx  = sqrt(sum_dx2[i] / n_pairs[i] - mean_dx * mean_dx);
        double rms_dy  = sqrt(sum_dy2[i] / n_pairs[i] - mean_dy * mean_dy);
        std::cout << Form("  %-4s | %7lld | %8.2f %6.2f  | %8.2f %6.2f",
                          layer_names[i], n_pairs[i],
                          mean_dx, rms_dx, mean_dy, rms_dy) << std::endl;
    }

    std::cout << "\n[truth_reco] === Summary (|dx|,|dy| <= 10 mm) ===" << std::endl;
    std::cout << " Layer |  Pairs  |  dx_mean  dx_rms  |  dy_mean  dy_rms" << std::endl;
    std::cout << "-------|---------|-------------------|-------------------" << std::endl;
    for (int i = 0; i < nLayers; i++) {
        if (n_pairs_in[i] == 0) {
            std::cout << Form("  %-4s | %7lld |       --        |       --",
                              layer_names[i], n_pairs_in[i]) << std::endl;
            continue;
        }
        double mean_dx = sum_dx_in[i] / n_pairs_in[i];
        double mean_dy = sum_dy_in[i] / n_pairs_in[i];
        double rms_dx  = sqrt(sum_dx2_in[i] / n_pairs_in[i] - mean_dx * mean_dx);
        double rms_dy  = sqrt(sum_dy2_in[i] / n_pairs_in[i] - mean_dy * mean_dy);
        std::cout << Form("  %-4s | %7lld | %8.2f %6.2f  | %8.2f %6.2f",
                          layer_names[i], n_pairs_in[i],
                          mean_dx, rms_dx, mean_dy, rms_dy) << std::endl;
    }

    // ── Draw and save per-layer histograms as PNG ──
    gStyle->SetOptStat(1110);
    gStyle->SetOptFit(1);

    TString outdir = "analysis/plots";
    gSystem->mkdir(outdir, kTRUE);

    for (int i = 0; i < nLayers; i++) {
        TCanvas *c2 = new TCanvas(Form("c_%s", layer_names[i]),
                                   Form("%s Truth vs Reco", layer_names[i]), 1600, 1000);
        c2->Divide(2, 1);

        c2->cd(1);
        gPad->SetLeftMargin(0.15);
        h_dx[i]->SetLineColor(kBlue);
        h_dx[i]->Draw();
        if (n_pairs[i] > 0) h_dx[i]->Fit("gaus", "Q");

        c2->cd(2);
        gPad->SetLeftMargin(0.15);
        h_dy[i]->SetLineColor(kRed);
        h_dy[i]->Draw();
        if (n_pairs[i] > 0) h_dy[i]->Fit("gaus", "Q");

        c2->SaveAs(Form("%s/truth_reco_%s.png", outdir.Data(), layer_names[i]));
        delete c2;
        std::cout << "[truth_reco] " << outdir << "/truth_reco_" << layer_names[i] << ".png saved" << std::endl;
    }

    // ── Combined L1-L6 plots ──
    TCanvas *call = new TCanvas("c_all", "L1-L6 Combined", 1600, 500);
    call->Divide(3, 1);

    call->cd(1); gPad->SetLeftMargin(0.15);
    h_dx_all->SetLineColor(kBlue);
    h_dx_all->Draw();
    if (h_dx_all->GetEntries() > 0) h_dx_all->Fit("gaus", "Q");

    call->cd(2); gPad->SetLeftMargin(0.15);
    h_dy_all->SetLineColor(kRed);
    h_dy_all->Draw();
    if (h_dy_all->GetEntries() > 0) h_dy_all->Fit("gaus", "Q");

    call->cd(3); gPad->SetLeftMargin(0.15);
    h_dx_all->SetLineColor(kBlue);
    h_dx_all->Draw();
    h_dy_all->SetLineColor(kRed);
    h_dy_all->Draw("SAME");
    TLegend *leg = new TLegend(0.65, 0.75, 0.88, 0.88);
    leg->AddEntry(h_dx_all, "dx", "l");
    leg->AddEntry(h_dy_all, "dy", "l");
    leg->Draw();

    call->SaveAs(Form("%s/truth_reco_all.png", outdir.Data()));
    std::cout << "[truth_reco] " << outdir << "/truth_reco_all.png saved" << std::endl;
    delete call;

    TString rootname = filename;
    rootname.ReplaceAll(".root", "_truth_reco.root");
    TFile *fout = TFile::Open(rootname, "RECREATE");
    for (int i = 0; i < nLayers; i++) {
        h_dx[i]->Write();
        h_dy[i]->Write();
    }
    fout->Close();
    std::cout << "[truth_reco] Histograms saved: " << rootname << std::endl;

    f->Close();
}
