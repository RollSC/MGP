#include <torch/script.h>

int main() {
    torch::jit::script::Module module = torch::jit::load("/home/user/projects/SourceCode/my_test/lomac_both_ts_n20_p15.pt");
    module.eval();

    // 准备输入张量 data，形状 [B, F, N]，dtype float32，放在 CPU 上
    // torch::Tensor data = torch::rand({B, F, N}; // 例如从文件读取、或用 from_blob 构造
     std::vector<float> buf(1 * 26 * 20, 0.0f);
    torch::Tensor data = torch::from_blob(buf.data(), {1, 26, 20}, torch::TensorOptions().dtype(torch::kFloat32)).clone();

    std::vector<torch::jit::IValue> inputs;
    inputs.emplace_back(data);

    // 1) 调用 forward
    torch::Tensor pred = module.forward(inputs).toTensor();

    // 2) 调用 both
    torch::jit::IValue result = module.get_method("both")(inputs);
    auto tuple = result.toTuple();
    torch::Tensor features = tuple->elements()[0].toTensor();
    torch::Tensor q        = tuple->elements()[1].toTensor();
    std::cout<<"features:\n"<<features<<std::endl;
    std::cout<<"q:\n"<<q<<std::endl;
}